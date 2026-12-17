/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef LONE_LISP_SEGMENT_HEADER
#define LONE_LISP_SEGMENT_HEADER

#include <lone/types.h>
#include <lone/segment.h>

#include <lone/lisp/types.h>

struct lone_lisp_segment {
	struct lone_lisp_value modules;
	struct lone_lisp_value path;
	struct {
		bool follows;
		struct lone_lisp_reader reader;
	} program;
};

/* Decodes the lone embedded segment descriptor table.
 * If { program follows } is present, the reader is
 * positioned at the embedded program and can easily
 * be used to evaluate it.
 */
void lone_lisp_segment_decode_descriptor(struct lone_lisp *lone,
		struct lone_lisp_segment *segment,
		lone_elf_native_segment *native_segment);

#endif /* LONE_LISP_SEGMENT_HEADER */
