# Empty bytes

`(new 0)` and `b""` both have a byte count of zero.
The new object can grow. The literal is frozen.

Although logically empty, both values still have
an implicit [trailing null byte](trailing-nul.md). The new object
can also have its memory capacity managed
independently of the byte count.

## Reserving space

The first argument to `new` is the logical count.
`(new 2048)` results in a bytes object with 2048
zero bytes. Appending data will write at offset 2048.

The optional second argument to `new` is the initial
memory capacity. It defaults to the logical count,
so `(new 0)` is equivalent to `(new 0 0)`.

The requested capacity must be at least as large
as the count. The allocator may provide more space
than requested. `(capacity b)` queries it.

If the intent is to gradually append 2048 bytes,
the space can be reserved ahead of time. With an
initial count of zero, appending data will start
at offset zero.

```lisp
(import (lone print quote set)
        (bytes new count empty? append append-scalar zero?))

(set b (new 0 2048))
(print b)                   ; b""
(print (count b))           ; 0
(print (empty? b))          ; true
(print (zero? b))           ; true

(append b "A")
(append-scalar b 'u8 66)
(print b)                   ; b"AB"
(print (count b))           ; 2
(print (empty? b))          ; false
```

It is also possible to use the `reserve` function.
`(reserve b 2048)` ensures enough capacity for a
count of at least 2048 logical bytes in total.
Contents and count are not changed.

`zero?` tests whether every byte is zero.
`empty?` tests whether the byte _count_ is zero.
For example, `b"\0"` contains one zero byte.
`zero?` returns true and `empty?` returns false.

## Valid offsets

The logical byte count determines the addressable range.
An empty bytes value remains empty even after `reserve`.

Both of the following calls signal `index-error`.

```lisp
(import (lone quote)
        (bytes new read-scalar write-scalar))

(read-scalar (new 0) 'u8 0)
(write-scalar (new 0) 'u8 0 65)
```
