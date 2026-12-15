# The trailing NUL

`b"asd"` contains three logical bytes.
`(new 3 8)` contains three logical bytes
and has room for at least eight bytes.

However, lone implicitly maintains storage
for an additional zero byte located just
past the logical end: the trailing null byte,
also known as the NUL character of ASCII fame.
Texts and symbols also have it.

When we pass any of these values as an argument to
`system-call`, the kernel gets the address of the
first byte.

The purpose of the trailing NUL is to facilitate
the use of Linux kernel interfaces that expect
NUL-terminated data, most often C strings.

## Pathnames

The [`openat`] system call takes a pointer
to a [pathname]. There's no argument for
its length. The kernel reads bytes up to
the first NUL.

Pathnames need not be UTF-8 encoded text.
They can consist of arbitrary bytes with
the exception of NUL, precisely because
NUL terminates strings. Using lone bytes
values instead of texts could very well
be necessary to open a weirdly named file.

`"asd"` and `b"asd"` can both be passed
directly to `openat`, but `b"asd\xff"`
cannot be represented as a lone text value.

The implicit trailing NUL ensures that
the above values work seamlessly.

It's also possible to explicitly include a NUL.
Passing `b"asd\0xyz"` is equivalent to passing
`b"asd"`: the kernel stops when it sees the `\0`.

## Writing bytes

The [`write`] system call takes a byte count.
It is possible to choose whether to include
the trailing NUL in the output.

```lisp
(import (lone quote set)
        (bytes count)
        (math +)
        (linux system-call))

(set b b"asd")
(system-call 'write 1 b (count b))        ; 61 73 64
(system-call 'write 1 b (+ 1 (count b)))  ; 61 73 64 00

(set b b"a\0sd")
(system-call 'write 1 b (count b))        ; 61 00 73 64
(system-call 'write 1 b (+ 1 (count b)))  ; 61 00 73 64 00
```

## Foreign memory

Lone bytes values also serve as lone's pointers:
they can provide a view into memory not owned by
lone itself, such as an arbitrary data structure
from another system, perhaps a foreign library,
or even from the Linux kernel itself.

Lone can't guarantee a trailing NUL for memory
it doesn't own. For example, the `random` entry
in the Linux auxiliary vector points to a buffer
of exactly 16 bytes. The lone bytes value merely
wraps around it as-is. It cannot be assumed that
there's a NUL after those 16 bytes. On the other
hand, a copy made with `(slice b 0)` does have
the null byte.

The `foreign?` primitive can be used to determine
whether a bytes value points to foreign memory.

```lisp
(import (lone print quote set)
        (bytes foreign? slice)
        (linux auxiliary-vector)
        (table get))

(set b (get auxiliary-vector 'random))
(print (foreign? b))                      ; true
(print (foreign? (slice b 0)))            ; false
```

## Allocation

`new` adds one to the requested capacity.
`(new 0 16)` requests 17 bytes of memory,
one of which is reserved for the trailing
null byte.

[`openat`]: https://man7.org/linux/man-pages/man2/open.2.html
[pathname]: https://man7.org/linux/man-pages/man7/pathname.7.html
[`write`]: https://man7.org/linux/man-pages/man2/write.2.html
