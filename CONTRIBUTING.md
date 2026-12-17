# Contributing to lone lisp

Your contribution is greatly appreciated. Thank you!

## Reporting bugs

If you have found a security vulnerability,
then please [report it privately](SECURITY.md).

For general bugs, please [open an issue](https://github.com/lone-lang/lone/issues)
that includes:

 - A general description of the problem
 - The smallest lone lisp program that reproduces the problem
 - The steps necessary to reproduce the problem,
   including commands that must be run
 - The expected result and what happened instead

Lone lisp programs are especially valuable
because they can be added to the test suite
as regression tests!

Please also include:

 - The commit: `git rev-parse HEAD`
 - Your architecture: `uname -m`
 - Compiler and its version: `gcc --version` or `clang --version`
 - The exact `make` command that was used: for example, `make LTO=yes`

## Proposing changes

If you're proposing a language change, show me a program you'd
like to write and how you'd write it in lone lisp today.

It's worth discussing a large change in an issue
_before_ implementing it. For non-breaking changes,
small fixes, optimizations, tests, documentation
improvements, feel free to send a pull request directly.

## Building and testing

On `x86_64` or `aarch64` Linux, you'll need:

 - GNU make
 - GCC or clang
 - Linux UAPI headers
 - bash >= 5.1
 - GNU coreutils >= 9.5

From the repository root:

    make test

This will build lone and run the full test suite.

See the README for [build options](README.md#building)
and [the test file format](README.md#testing).

For a bug fix, write a test that fails before the fix
and passes afterwards. Put it beside a related test
under [`test/`](test/). A test case is a directory
with no subdirectories. If you nest a new test inside
an existing one, the test runner skips the original.

For most tests, there will be two files:

 - `input` is a lone lisp program
 - `output` is what the program should `print` to standard output

For example, the [`after-append` test][after-append]
appends a single NUL character to an empty buffer.
Now `empty?` returns `false` even though `zero?`
still returns `true`.

To run just one test, give `make` the path to its directory.

    make 'test/lone/lisp/modules/intrinsic/bytes/empty?/after-append'

Use C when you need to inspect the interpreter's internals.
For example, [the C tests for bytes](source/tests/lone/lisp/bytes.c)
check the [trailing NUL](documentation/bytes/trailing-nul.md)
that lone maintains just past the end of a buffer.

## Sending a pull request

Open a [pull request](https://github.com/lone-lang/lone/pulls)
against `master`. Explain the problem you're solving and how you
have tested the change. If you change how lone behaves, include
a test and update any relevant [documentation](documentation/).

Follow the style of the surrounding code.
Lone uses a modified version of the Linux
kernel coding style.

Lone runs directly on Linux without libc.
No dependencies are allowed. Please keep
the interpreter freestanding.

Lone is supposed to be able to cope with extreme environments,
such as [being booted as Linux's PID 1](documentation/examples/init.md).
When suggesting or contributing changes and new features,
please consider what happens if lone is the init system,
if lone is in a non-standard Linux system that doesn't
follow POSIX traditions, if there is no shell, if there
is no `HOME` directory, if there are no "standard" file
descriptors, and so on. Please attempt to rely on the
fewest conventions possible. The goal is to rely _only_
on Linux.

I review one commit at a time. Keep commits small and focused.
A series of commits that each change a single thing is better
than one massive commit that changes thousands of lines.
Lone should be buildable and have a passing test suite
in every commit. This preserves git bisectability.

For example, adding `empty?` took two commits:

 1. [`bytes: extract unary operation helper function`][helper]
    moved argument checking out of `count` without changing its behavior.
 2. [`bytes: add empty? primitive`][empty] reused the helper function
    and added the new primitive, its tests and documentation.

Start the subject with the part of Lone you're changing.
Use the body to explain why the change is worth making.

## AI-assisted contributions

AI-assisted contributions are welcome.
Contributions are judged solely on their quality.

You are still responsible for everything you submit.
Review the code yourself and be prepared to explain
how it works. I may ask you to revise it until it's
ready to merge. I may ask you to reorganize the commits
in order to produce a good history.

No advertising in commit messages. This includes
`Co-authored-by` trailers for large language models.

[after-append]: test/lone/lisp/modules/intrinsic/bytes/empty%3F/after-append/
[helper]: https://github.com/lone-lang/lone/commit/c4dbff2bf69dac5fab2d77b1fc953f6e2f5554ae
[empty]: https://github.com/lone-lang/lone/commit/77e255a68355823fd16c0c5623a973daa18b36a2
