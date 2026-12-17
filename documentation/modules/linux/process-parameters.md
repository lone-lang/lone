# Linux process parameters

When Linux starts a program, it places the argument count,
arguments, environment and auxiliary vector on the initial
stack. The `linux` module exports these values to lone lisp
programs.

Linux arguments and environment values are arbitrary
non-NUL bytes and may or may not be valid Unicode text.

```lisp
(import (lone print quote)
        (linux argument-count arguments environment auxiliary-vector))

(print
  argument-count
  arguments
  environment
  (environment b"HOME")
  auxiliary-vector
  (auxiliary-vector 'executable-file-name)
  (auxiliary-vector 'secure))
```

`argument-count` is the number of entries in the `arguments` vector,
including the first argument, typically assumed to be the program name.
When running lone directly, the caller of `execve` supplies the first
argument. It can differ from `executable-file-name`.

`environment` maps frozen bytes keys to bytes or nil. Lone splits each
entry at the first `=` into keys and values. Without an `=`, the entire
entry becomes the key. For repeated names, the last value wins.

| Environment entry   | Key      | Value              |
| ------------------- | -------- | ------------------ |
| `KEY`               | `b"KEY"` | `()`               |
| `KEY=`              | `b"KEY"` | `b""`              |
| `KEY=value1=value2` | `b"KEY"` | `b"value1=value2"` |
| `=value`            | `b""`    | `b"value"`         |

Looking up a missing key also returns nil. Iterating the table
with `each` from the `table` module visits bare names and their
`()` values.

The `auxiliary-vector` table uses symbol keys.
An absent key yields `()`. The `platform`,
`base-platform` and `executable-file-name`
entries are bytes, if present. The `secure`
and `not-ELF` flags are booleans. The former
reports whether Linux is requesting secure execution.
The latter indicates an executable format other than ELF.
The `unknown` table, when present, maps unrecognized
auxiliary vector tags to their integer values.
