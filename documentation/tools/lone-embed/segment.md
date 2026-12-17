# The embedded segment

Two ELF program headers describe the same data in the
interpreter's executable. A page-aligned `PT_LOAD` tells
Linux to map the data into the process's address space.
`PT_LONE` tells lone where to find the embedded segment
and exactly how many bytes to read.

Lone lisp will introspect into its own ELF program image
at runtime and look for this special embedded segment.
From it, lone can load interpreter configuration parameters,
embedded modules and a program to execute.

The embedded segment can be added to the interpreter at any time
after it's been compiled and linked. The purpose-built `lone-embed`
tool edits the ELF and appends the `PT_LONE` segment.

The segment could theoretically contain arbitrary data.
Lone first attempts to read a segment descriptor table
in order to make sense of its contents. The descriptor
is an ordinary lone lisp table which is read in as data.

## The segment descriptor table

This example fully illustrates
the segment and its descriptor:

```lisp
{
  path []
  modules {
    (answer) "
      (import (lone set))
      (set value 42)
      (export value)
    "
  }
  program follows
}

(import (lone print) (answer value))
(print "The answer is" value)
```

### The module search `path`

The `path` configures which directories lone will
attempt to search for modules.

Without an embedded segment, lone will only search
whatever current directory it was in when it started.
Not including `path` in the descriptor table has the
same effect.

An explicit `path` replaces the entire search path
with a vector of directories to search for modules.

For configuring just one directory, its corresponding
value can be used directly as the value of `path`.
All of the following specifications cause lone to
search the same directory.

```lisp
{ path "/lone/modules" }
{ path b"/lone/modules" }
{ path ("/" "lone" "modules") }
{ path ["/lone/modules"] }
```

A vector is used to search multiple directories in order.
It is recommended to go from specific to general,
from user to system.

```lisp
{ path [b"."
        (HOME ".lone" "modules")
        (HOME ".local/lib/lone/modules")
        "/usr/lib/lone/modules"] }
```

Directories can be represented in any of three ways:

1. Bytes and texts
2. Symbols
3. Lists

#### Bytes and texts

Texts and bytes are the simplest way to configure the path.
These values simply specify the exact paths to search in.

```lisp
{ path "/usr/lib/lone/modules" }
{ path ["." "/usr/lib/lone/modules"] }
{ path b"some/non/unicode/path" }
```

Lone takes these values literally. They must not
be empty and must not contain NUL characters.
Texts must be valid UTF-8, but bytes can contain
arbitrary non-NUL characters: `b"local-\xff"`.

`"~"` names a directory literally called `~`.
`:` is not interpreted as a list delimiter.
These are shell features and lone does not
implement them.

#### Symbols

Symbols resolve environment variables.

```lisp
{ path LONE_PATH }
{ path ["." LONE_PATH] }
```

This allows users to configure paths
relative to their home directories:

```bash
export LONE_PATH=~/.local/lib/lone/modules
lone < program.ln
```

Lone does not expand `~`, the shell does.
Lone interprets the value as one directory,
including any colons.

If the value of `path` is a symbol and the variable
is missing or empty, the search path will be empty.

#### Lists

Lists allow composing symbols, bytes and texts.

```lisp
{ path (HOME ".local" "lib" "lone" "modules") }
{ path ["." (HOME ".local" "lib" "lone" "modules")] }
```

Lone joins the components with `/`.
The entries `"a/b/c"`, `("a" "b" "c")`
and `("a/b" "c")` all name the same
directory.

Symbols can appear anywhere in a list.
`LONE_PATH`, `[LONE_PATH]` and `[(LONE_PATH)]`
are all equivalent values for `path`.

Lone resolves environment variables
in the common `key=value` format
and uses the raw bytes of the value
of each variable as the component.

If any variable is missing or empty,
lone skips the entire path entry.
For example:

```lisp
{ path [(HOME ".local/lib/lone" ARCH "modules")] }
```

Requires both `HOME` and `ARCH`.

### The embedded `modules`

The `modules` table maps module names to their source code.
Module names are lists of symbols like `(package subsystem)`.
Module source code is stored as a text/bytes value, and is not
evaluated until the module is first imported. With `path []`,
only lone's own intrinsic modules and these embedded modules
are available, allowing fully self-contained and isolated
applications.

### The `program` directive

If `program follows` is present, lone continues reading
after the descriptor table's closing brace, evaluating
lisp forms in order. Works just like a `.ln` file.

`follows` is a symbol. Any other value for `program`
is an error.

Without a `program` directive, lone ignores any data
after the table and defaults to reading a program
from standard input. With `program follows`, lone
will not read from standard input.

## How to use the embedded segment

The process is simple:

1. Build lone and its tools
2. Make a copy of the unmodified interpreter
3. Use `lone-embed` to add an embedded segment to the copy

Save the [first example](#the-segment-descriptor-table) as
`segment` and run these commands from inside the repository
root on x86_64:

```bash
make lone tools
cp build/x86_64/lone build/x86_64/example
build/x86_64/tools/lone-embed build/x86_64/example segment
build/x86_64/example
```

The output is:

```
"The answer is"
42
```
