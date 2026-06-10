# Reading, writing, appending

Lone's bytes module has functions that make it easy
to build binary structures piece by piece.

## Appending

`(append bytes source)` copies the data from a text,
symbol or bytes value to the end of `bytes`.
Texts and symbols already have a defined
encoding and bytes can be copied as is.

Ambiguity surfaces when serializing other kinds of objects.
Even the simplest of integers has signed _and_ unsigned
representations, and byte order starts mattering beyond
8 bits. `(append-scalar b type value)` solves this by
allowing the user to specify how to encode the argument.

## Integer types

Integer types are specified by symbols. For example,
`u16be` means unsigned, 16 bits wide, big endian.

| Symbol  | Bits | Bytes | Signedness | Byte order    |
|---------|-----:|------:|:-----------|---------------|
| `u8`    |    8 |     1 | Unsigned   | —             |
| `s8`    |    8 |     1 | Signed     | —             |
| `u16`   |   16 |     2 | Unsigned   | Native        |
| `s16`   |   16 |     2 | Signed     | Native        |
| `u16le` |   16 |     2 | Unsigned   | Little endian |
| `s16le` |   16 |     2 | Signed     | Little endian |
| `u16be` |   16 |     2 | Unsigned   | Big endian    |
| `s16be` |   16 |     2 | Signed     | Big endian    |
| `u32`   |   32 |     4 | Unsigned   | Native        |
| `s32`   |   32 |     4 | Signed     | Native        |
| `u32le` |   32 |     4 | Unsigned   | Little endian |
| `s32le` |   32 |     4 | Signed     | Little endian |
| `u32be` |   32 |     4 | Unsigned   | Big endian    |
| `s32be` |   32 |     4 | Signed     | Big endian    |
| `u64`   |   64 |     8 | Unsigned   | Native        |
| `s64`   |   64 |     8 | Signed     | Native        |
| `u64le` |   64 |     8 | Unsigned   | Little endian |
| `s64le` |   64 |     8 | Signed     | Little endian |
| `u64be` |   64 |     8 | Unsigned   | Big endian    |
| `s64be` |   64 |     8 | Signed     | Big endian    |

There's only one way to order a single byte,
so there are no byte order variants for 8-bit
integers.

## Offsets

Offsets start at zero. There are no alignment requirements,
and misaligned reads and writes are perfectly supported.

`(width type)` returns the width in bytes. Adding it
to the offset of a field in a packed data structure
gets you the offset of the next field.

## Reading and writing

`(read-scalar b type offset)` reads a value from `b`
of the specified `type` and starting at `offset`.
`(write-scalar b type offset value)` overwrites
those same bytes in place and returns `b`.

These operations are bounds checked:
both reads and writes must fit within
`(count b)` bytes.

## Signals

| Signal                 | Cause                                             | Recover with new   |
|------------------------|---------------------------------------------------|--------------------|
| `arity-error`          | Too few or too many arguments                     | Argument list      |
| `type-error`           | Improper argument list                            | Argument list      |
| `type-error`           | Wrong argument type or unknown type symbol        | Offending argument |
| `index-error`          | Negative offset or access past the end            | Offset             |
| `range-error`          | Integer outside the specified type's range        | Integer            |
| `integer-overflow`     | A 64-bit read exceeds the range of a lone integer | Offset             |
| `integer-overflow`     | The allocation size overflows during append       | Target bytes       |
| `frozen-error`         | Writing or appending to frozen bytes              | Target bytes       |
| `foreign-memory-error` | Appending to memory that lone does not own        | Target bytes       |

Lone integers are signed and 56 bits wide.
Transparent support for integers wider than
56 bits is planned but not yet implemented.
A 64-bit read signals `integer-overflow` if
the value doesn't fit in a lone integer.

All these signals are resumable. By intercepting the signal,
the handler receives the offending argument and can call the
continuation with a replacement to continue the computation.

## Example

This lone lisp program creates a bytes value,
appends 258 in big endian byte order, then
reads out those bytes as little endian to
get 513.

```lisp
(import (lone print quote set)
        (bytes new count append append-scalar read-scalar write-scalar width))

(set b (new 0))
(append b "A")
(append-scalar b 'u16be 258)

(print b)                              ; b"A\x01\x02"
(print (width 'u16be))                 ; 2
(print (read-scalar b 'u16be 1))       ; 258
(print (read-scalar b 'u16le 1))       ; 513
(print (write-scalar b 'u16le 1 258))  ; b"A\x02\x01"
(print (count b))                      ; 3
```
