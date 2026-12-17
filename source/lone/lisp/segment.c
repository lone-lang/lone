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
	lone_lisp_reader_for_bytes(lone, reader, bytes);

	if (bytes.count == 0) {
		/* empty lone segment */ return lone_lisp_nil();
	}

	descriptor = lone_lisp_read(lone, reader);
	if (reader->status.error || !lone_lisp_is_table(lone, descriptor)) {
		/* corrupt or invalid segment */ linux_exit(-1);
	}

	return descriptor;
}

static struct lone_lisp_value read_field(struct lone_lisp *lone, struct lone_lisp_value descriptor,
		char *name, lone_lisp_predicate_function is_valid)
{
	struct lone_lisp_value symbol;
	struct lone_lisp_optional_value field;

	if (lone_lisp_is_nil(descriptor)) { return lone_lisp_nil(); }

	symbol = lone_lisp_intern_c_string(lone, name);
	field = lone_lisp_table_get_own(lone, descriptor, symbol);

	if (!field.present) { return lone_lisp_nil(); }
	if (!is_valid(lone, field.value)) { /* invalid descriptor field */ linux_exit(-1); }

	return field.value;
}

static bool is_populated_list(struct lone_lisp *lone, struct lone_lisp_value value)
{
	return lone_lisp_is_list(lone, value) && !lone_lisp_is_nil(value);
}

static bool is_module_path(struct lone_lisp *lone, struct lone_lisp_value value)
{
	return lone_lisp_is_vector(lone, value)
	    || lone_lisp_has_bytes(lone, value)
	    || is_populated_list(lone, value);
}

static bool is_program_marker(struct lone_lisp *lone, struct lone_lisp_value value)
{
	return lone_lisp_is_identical(lone, value, lone_lisp_intern_c_string(lone, "follows"));
}

void lone_lisp_segment_decode_descriptor(struct lone_lisp *lone,
		struct lone_lisp_segment *segment,
		lone_elf_native_segment *native_segment)
{
	struct lone_lisp_value descriptor, program;

	descriptor = read_descriptor(lone, native_segment, &segment->program.reader);

	segment->modules = read_field(lone, descriptor, "modules", lone_lisp_is_table);
	segment->path = read_field(lone, descriptor, "path", is_module_path);

	program = read_field(lone, descriptor, "program", is_program_marker);
	segment->program.follows = !lone_lisp_is_nil(program);
}
