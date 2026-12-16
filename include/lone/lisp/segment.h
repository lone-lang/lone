/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef LONE_LISP_SEGMENT_HEADER
#define LONE_LISP_SEGMENT_HEADER

#include <lone/types.h>
#include <lone/segment.h>

#include <lone/lisp/types.h>

/* true if the reader is positioned at an embedded program */
bool lone_lisp_configure_from_embedded_segment(struct lone_lisp *lone,
		lone_elf_native_segment *segment, struct lone_lisp_reader *reader);

#endif /* LONE_LISP_SEGMENT_HEADER */
