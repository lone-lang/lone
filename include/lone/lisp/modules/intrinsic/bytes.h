/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef LONE_LISP_MODULES_INTRINSIC_BYTES_HEADER
#define LONE_LISP_MODULES_INTRINSIC_BYTES_HEADER

#include <lone/lisp/definitions.h>
#include <lone/lisp/types.h>

/* ╭────────────────────────────────────────────────────────────────────────╮
   │                                                                        │
   │    Bytes operations.                                                   │
   │                                                                        │
   ╰────────────────────────────────────────────────────────────────────────╯ */

void lone_lisp_modules_intrinsic_bytes_initialize(struct lone_lisp *lone);

LONE_LISP_PRIMITIVE(bytes_new);
LONE_LISP_PRIMITIVE(bytes_is_zero);

LONE_LISP_PRIMITIVE(bytes_append);
LONE_LISP_PRIMITIVE(bytes_append_scalar);
LONE_LISP_PRIMITIVE(bytes_from_text);
LONE_LISP_PRIMITIVE(bytes_slice);
LONE_LISP_PRIMITIVE(bytes_concatenate);
LONE_LISP_PRIMITIVE(bytes_width);
LONE_LISP_PRIMITIVE(bytes_read_scalar);
LONE_LISP_PRIMITIVE(bytes_write_scalar);
LONE_LISP_PRIMITIVE(bytes_reserve);
LONE_LISP_PRIMITIVE(bytes_count);
LONE_LISP_PRIMITIVE(bytes_capacity);
LONE_LISP_PRIMITIVE(bytes_is_empty);
LONE_LISP_PRIMITIVE(bytes_is_foreign);

#endif /* LONE_LISP_MODULES_INTRINSIC_BYTES_HEADER */
