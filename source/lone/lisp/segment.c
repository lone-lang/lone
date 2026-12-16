/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/segment.h>

#include <lone/lisp/segment.h>
#include <lone/lisp/reader.h>

#include <lone/linux.h>

static struct lone_lisp_value read_descriptor(struct lone_lisp *lone,
		lone_elf_native_segment *segment, struct lone_lisp_reader *reader)
{
	struct lone_bytes bytes;
	struct lone_lisp_value descriptor;

	bytes = lone_segment_bytes(segment);

	if (bytes.count == 0) {
		/* empty lone segment */ return lone_lisp_nil();
	}

	lone_lisp_reader_for_bytes(lone, reader, bytes);
	descriptor = lone_lisp_read(lone, reader);
	if (reader->status.error || !lone_lisp_is_table(lone, descriptor)) {
		/* corrupt or invalid segment */ linux_exit(-1);
	}

	return descriptor;
}

static bool is_program_marker(struct lone_lisp *lone, struct lone_lisp_value value)
{
	return lone_lisp_is_identical(lone, value, lone_lisp_intern_c_string(lone, "follows"));
}

bool lone_lisp_configure_from_embedded_segment(struct lone_lisp *lone,
		lone_elf_native_segment *segment, struct lone_lisp_reader *reader)
{
	struct lone_lisp_value descriptor, symbol, modules;
	struct lone_lisp_optional_value program;

	descriptor = read_descriptor(lone, segment, reader);
	if (lone_lisp_is_nil(descriptor)) { return false; }

	symbol = lone_lisp_intern_c_string(lone, "modules");
	modules = lone_lisp_table_get(lone, descriptor, symbol);

	symbol = lone_lisp_intern_c_string(lone, "program");
	program = lone_lisp_table_get_own(lone, descriptor, symbol);
	if (program.present && !is_program_marker(lone, program.value)) {
		/* invalid program marker */ linux_exit(-1);
	}

	lone->modules.embedded = modules;
	return program.present;
}
