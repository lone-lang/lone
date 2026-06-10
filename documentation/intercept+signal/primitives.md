# Emitting signals from primitives

The `(signal tag value)` lisp primitive emits a signal
that `(intercept clauses body...)` can intercept.
However, it only works at the lisp level.
A function to signal errors from C code
is also necessary. This document describes
how C primitives emit signals.

## The optional type

Functions that can fail return a small structure:

    struct lone_lisp_optional_value {
        bool present;
        struct lone_lisp_value value;
    };

The `present` boolean tells the caller
whether or not a value was returned.
If `true`, the `lone_lisp_value` is
valid and can be safely consumed.
If `false`, the value is undefined
unless the function specifies otherwise.
Functions may initialize it
but are not required to.

These values are returned in registers on both
`x86_64` and `aarch64`: `rax`/`rdx` and `x0`/`x1`,
respectively. It costs about the same as a
`struct lone_lisp_value` return. This avoids
out parameters and address taking, simplifying
the interface and leading to better optimization.

## The programming interface

Lone primitives emit signals through a single function:

    long
    lone_lisp_signal_emit(struct lone_lisp *lone,
                          struct lone_lisp_machine *machine,
                          long step,
                          struct lone_lisp_value tag,
                          struct lone_lisp_value value);

It sets `machine->applicable` to the `signal` primitive
and `machine->list` to the `(tag value)` argument list.
The return value must be returned by the calling primitive
to the machine. The `step` parameter selects between two
control-flow modes: abandon and resume.

### Abandoning

Passing `-2` causes the machine to tail apply the `signal`
primitive in the caller's context. The calling primitive
must first pop any partial state it had pushed to the stack.
The primitive cannot be resumed.

If signal captures a continuation and it is later called,
it will cause the primitive itself to return the value
passed to the continuation.

Example of tail apply error signaling:

    if (!lone_lisp_is_integer(lone, index)) {
        return lone_lisp_signal_emit(lone, machine, -2, type_error, index);
    }

Example that uses optional:

    optional = succeed_or_fail(argument);

    if (!optional.present) {
        return lone_lisp_signal_emit(lone, machine, -2, error, context);
    }

    actual = optional.value;

    /* Consume value... */

Use `-2` when the primitive has no meaningful way to continue:
a type mismatch that cannot be corrected from the handler's reply,
or an unrecoverable invariant violation.

A real example is `table/each`: it snapshots a table's generation
before each callback, and if the callback reallocates the entries
array (a resize or a shape deoptimization) the iterator's position
index no longer maps to the layout. No substitute can repair it,
so `each` abandons with `iteration-invalidated`. A handler recovers
by re-calling `each` on the reordered table. A continuation, if
captured and resumed, returns its value as the result of `each`.

By the time [`each`](../../source/lone/lisp/modules/intrinsic/table.c)
checks the generation, it has already popped the table,
the function, the index and the saved generation.

    return lone_lisp_signal_emit(lone, machine, -2,
            lone->symbols.tags.iteration_invalidated, table);

### Resuming

Passing a positive step value makes the machine
save the calling primitive's step frame before
applying `signal`. If an interceptor's handler
captures a continuation, lisp code can, at any
later point, attempt to resume the primitive's
execution by calling the continuation. This will
resume the primitive at the specified step number,
and the value passed to the continuation will be
stored in `machine->value`. This enables primitives
to recover from errors when the handler provides a
substitute value.

The machine saves the step number, the primitive and
the environment. The primitive itself has to save
whatever else it'll need.

    case 0:

        arguments = lone_lisp_machine_pop_value(lone, machine);
        /* Destructure arguments into partial and argument. */

    validate_and_consume:

        optional = succeed_or_fail(argument);

        if (!optional.present) {
            lone_lisp_machine_push_value(lone, machine, partial);
            return lone_lisp_signal_emit(lone, machine, 1, tag, argument);
        }

        actual = optional.value;

        /* Consume the value and push the result. */

        return 0;

    case 1: /* Resumed via continuation... */

        partial = lone_lisp_machine_pop_value(lone, machine);
        argument = machine->value;

        goto validate_and_consume;

If no handler uses a continuation, the primitive is simply
never resumed, and any state the primitive pushed before
emitting the signal is discarded along with all the frames.

A typical recovery pattern:

 1. Allocates the next unused step number for the resume case
 2. Saves any primitive state on the stack before emitting the signal
 3. Has the resume case unpack that state plus `machine->value`
 4. Then `goto`s the original code to revalidate the substitute

This example suspends the primitive due to an unacceptable argument
and signals the error tag to the caller, who may then resume
the primitive with a new replacement argument:

    case 0:

        argument = pop_value();

    validate:

        if (not_acceptable(argument)) {
            return lone_lisp_signal_emit(lone, machine, 1, tag, argument);
        }

        /* Proceed with argument... */

        return 0;

    case 1:

        argument = machine->value;

        goto validate;

If the value the primitive was resumed with is also unacceptable,
the validation resignals in the exact same way. The pattern handles
both successful recovery and repeated failure uniformly.

### The step argument

Currently, the `step` argument must be either `-2`
or a positive integer. For a positive step,
`lone_lisp_signal_emit` sets `machine->step` to `APPLY`.

`0` would be interpreted as "primitive done, result on stack top".
Negatives other than `-2` would be interpreted as tail return with
`machine->expression`. Neither is meaningful for signal emission.

### Tags

The tag must not be nil. It is normally a symbol which
is matched by identity. However, applicable values are
also accepted: functions, primitives, continuations,
generators, vectors, tables. Callers can use them to
build elaborate tag discriminators. Symbol matchers
will not match an applicable tag. Function matchers
receive the tag as their argument and decide for
themselves. Nil tags are rejected during dispatch.

```lisp
(import (lone print integer? lambda intercept signal))

(print
  (intercept
    ((integer? (lambda (value) value)))
    (signal 42 "Hello!")))  ; "Hello!"
```

The `integer?` function receives `42`
and the handler receives `"Hello!"`.

### Values

The emitted `value` carries context that the handler can use.
The value could be anything, but the convention is to provide
handlers with the offending input, whenever meaningful.

 - `type-error`: the value that had the wrong type
 - `index-error`: the offending index or byte offset
 - `arity-error`: the argument list or the excess arguments

For example, calling a table or vector with the arguments
`(1 2 3 4)` signals `arity-error` and the handler receives
`(3 4)`, representing the extra arguments.

In the case of `division-by-zero`, the value of the divisor
is already known, so the `/` primitive passes only the dividend
to the signal handler.

```lisp
(import (lone intercept lambda print quote)
        (math /))

(print
  (intercept
    (('division-by-zero (lambda (dividend resume)
                          (print dividend)  ; 12
                          (resume 3))))
    (/ 12 0)))                              ; 4
```

The handler receives `12`. Passing `3` to `resume`
restarts the division operation as `(/ 12 3)`.

Values can be arbitrarily rich: tables support any schema
a handler wants to consume.

## List of common errors

| Tag                     | Cause                                              | Value passed to the handler          |
|-------------------------|----------------------------------------------------|--------------------------------------|
| `arity-error`           | Wrong number of arguments                          | Argument list or excess arguments    |
| `type-error`            | Wrong type, unknown type symbol or improper list   | Offending argument or list           |
| `index-error`           | Invalid index or offset in a vector, text or bytes | Index or offset                      |
| `range-error`           | Count, capacity or integer to encode out of range  | Offending integer                    |
| `integer-overflow`      | Arithmetic, scalar read or allocation overflow     | Operand, byte offset or target bytes |
| `division-by-zero`      | Zero divisor                                       | Dividend                             |
| `frozen-error`          | Write, append or reserve on frozen bytes           | Frozen bytes                         |
| `foreign-memory-error`  | Append, reserve or freeze on foreign memory        | Bytes backed by foreign memory       |
| `invalid-unicode`       | Invalid code point or UTF-8 sequence               | Integer or bytes                     |
| `generator-exhausted`   | Calling a generator that has finished              | Generator                            |
| `generator-reentry`     | Calling a generator that's already running         | Generator                            |
| `iteration-invalidated` | Table generation changed during `each`             | Table                                |

Tags are most commonly symbols. Call sites introduce new tags as needed.
The table above is merely guidance for common cases.
It is not an exhaustive list nor a closed set.

## The `signal` primitive

The lone lisp primitive `(signal tag value)`
and the C function `lone_lisp_signal_emit`
converge on the same dispatch code.
The function applies the `signal` primitive:
the machine enters `APPLICATION` for the `signal`
primitive, whose step `0` destructures its arguments
and dispatches to the nearest matching `intercept`or.
Lisp level and C level signals follow the same path
from dispatch onward.
