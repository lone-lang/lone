/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/modules/intrinsic/text.h>
#include <lone/lisp/modules/intrinsic/lone.h>

#include <lone/lisp/machine.h>
#include <lone/lisp/machine/stack.h>
#include <lone/lisp/module.h>
#include <lone/lisp/utilities.h>
#include <lone/lisp/heap.h>

#include <lone/unicode.h>

#include <lone/linux.h>

void lone_lisp_modules_intrinsic_text_initialize(struct lone_lisp *lone)
{
	struct lone_lisp_value name, module;
	struct lone_lisp_function_flags flags;

	name = lone_lisp_intern_c_string(lone, "text");
	module = lone_lisp_module_for_name(lone, name);
	flags.evaluate_arguments = true;
	flags.evaluate_result = false;

	lone_lisp_module_export_primitive(lone, module, "to-symbol",
			"text_to_symbol", lone_lisp_primitive_text_to_symbol, module, flags);

	lone_lisp_module_export_primitive(lone, module, "join",
			"text_join", lone_lisp_primitive_text_join, module, flags);

	lone_lisp_module_export_primitive(lone, module, "concatenate",
			"text_concatenate", lone_lisp_primitive_text_concatenate, module, flags);

	lone_lisp_module_export_primitive(lone, module, "code-point-count",
			"text_code_point_count", lone_lisp_primitive_text_code_point_count, module, flags);

	lone_lisp_module_export_primitive(lone, module, "code-unit-count",
			"text_code_unit_count", lone_lisp_primitive_text_code_unit_count, module, flags);

	lone_lisp_module_export_primitive(lone, module, "code-point-at",
			"text_code_point_at", lone_lisp_primitive_text_code_point_at, module, flags);

	lone_lisp_module_export_primitive(lone, module, "from-code-point",
			"text_from_code_point", lone_lisp_primitive_text_from_code_point, module, flags);

	lone_lisp_module_export_primitive(lone, module, "from-bytes",
			"text_from_bytes", lone_lisp_primitive_text_from_bytes, module, flags);

	lone_lisp_module_export_primitive(lone, module, "slice",
			"text_slice", lone_lisp_primitive_text_slice, module, flags);
}

LONE_LISP_PRIMITIVE(text_to_symbol)
{
	struct lone_lisp_value arguments, text, symbol;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto destructure;

	case 1: /* resumed with replacement argument list */

		arguments = machine->value;

		if (!lone_lisp_is_list(lone, arguments)) {
			/* cannot destructure */
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.type_error,
					arguments
				);
		}

		goto destructure;

	case 2: /* resumed with replacement text from type-error */

		text = machine->value;

		goto check_text;

	default:
		__builtin_trap();
	}

destructure:

	if (lone_lisp_list_destructure(lone, arguments, 1, &text)) {
		/* wrong number of arguments: (to-symbol), (to-symbol "" "extra") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

check_text:

	if (!lone_lisp_is_text(lone, text)) {
		/* text not given: (to-symbol 123) */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				text
			);
	}

	symbol = lone_lisp_text_to_symbol(lone, text);

	lone_lisp_machine_push_value(lone, machine, symbol);
	return 0;
}

LONE_LISP_PRIMITIVE(text_join)
{
	struct lone_lisp_value arguments, text;
	struct lone_bytes joined;

	arguments = lone_lisp_machine_pop_value(lone, machine);

	joined = lone_lisp_join(lone,
			lone_lisp_list_first(lone, arguments),
			lone_lisp_list_rest(lone, arguments),
			lone_lisp_is_text);

	text = lone_lisp_text_transfer_bytes(lone, joined, true);

	lone_lisp_machine_push_value(lone, machine, text);
	return 0;
}

LONE_LISP_PRIMITIVE(text_concatenate)
{
	struct lone_lisp_value arguments, text;

	arguments = lone_lisp_machine_pop_value(lone, machine);

	text = lone_lisp_text_transfer_bytes(lone, lone_lisp_concatenate(lone, arguments, lone_lisp_is_text), true);

	lone_lisp_machine_push_value(lone, machine, text);
	return 0;
}

static size_t lone_lisp_text_code_point_count_of(struct lone_lisp *lone, struct lone_lisp_value text)
{
	struct lone_lisp_heap_value *heap_value;
	struct lone_unicode_utf8_validation_result validation;
	struct lone_bytes bytes;

	if (lone_lisp_is_inline_text(text)) {
		bytes = lone_lisp_inline_value_bytes(&text);
		validation = lone_unicode_utf8_validate(bytes);
		return validation.code_point_count;
	}

	heap_value = lone_lisp_heap_value_of(lone, text);

	if (heap_value->code_point_count_cached) {
		return heap_value->as.text.code_point_count;
	}

	validation = lone_unicode_utf8_validate(heap_value->as.text.bytes);
	heap_value->as.text.code_point_count = validation.code_point_count;
	heap_value->code_point_count_cached = true;

	return validation.code_point_count;
}

LONE_LISP_PRIMITIVE(text_code_point_count)
{
	struct lone_lisp_value arguments, text, count;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto destructure;

	case 1: /* resumed with replacement argument list */

		arguments = machine->value;

		if (!lone_lisp_is_list(lone, arguments)) {
			/* cannot destructure */
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.type_error,
					arguments
				);
		}

		goto destructure;

	case 2: /* resumed with replacement text from type-error */

		text = machine->value;

		goto check_text;

	default:
		__builtin_trap();
	}

destructure:

	if (lone_lisp_list_destructure(lone, arguments, 1, &text)) {
		/* wrong number of arguments: (code-point-count), (code-point-count "" "extra") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

check_text:

	if (!lone_lisp_is_text(lone, text)) {
		/* text not given: (code-point-count 123) */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				text
			);
	}

	count = lone_lisp_integer_create(lone_lisp_text_code_point_count_of(lone, text));

	lone_lisp_machine_push_value(lone, machine, count);
	return 0;
}

LONE_LISP_PRIMITIVE(text_code_unit_count)
{
	struct lone_lisp_value arguments, text, count;
	struct lone_bytes bytes;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto destructure;

	case 1: /* resumed with replacement argument list */

		arguments = machine->value;

		if (!lone_lisp_is_list(lone, arguments)) {
			/* cannot destructure */
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.type_error,
					arguments
				);
		}

		goto destructure;

	case 2: /* resumed with replacement text from type-error */

		text = machine->value;

		goto check_text;

	default:
		__builtin_trap();
	}

destructure:

	if (lone_lisp_list_destructure(lone, arguments, 1, &text)) {
		/* wrong number of arguments: (code-unit-count), (code-unit-count "" "extra") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

check_text:

	if (!lone_lisp_is_text(lone, text)) {
		/* text not given: (code-unit-count 123) */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				text
			);
	}

	bytes = lone_lisp_bytes_of(lone, &text);
	count = lone_lisp_integer_create(bytes.count);

	lone_lisp_machine_push_value(lone, machine, count);
	return 0;
}

LONE_LISP_PRIMITIVE(text_code_point_at)
{
	struct lone_lisp_value arguments, text, index_value;
	struct lone_unicode_utf8_decode_result decoded;
	struct lone_bytes bytes;
	lone_lisp_integer index;
	size_t code_point_count, i;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto destructure;

	case 1: /* resumed with replacement argument list */

		arguments = machine->value;

		if (!lone_lisp_is_list(lone, arguments)) {
			/* cannot destructure */
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.type_error,
					arguments
				);
		}

		goto destructure;

	case 2: /* resumed with replacement text from type-error */

		index_value = lone_lisp_machine_pop_value(lone, machine);
		text        = machine->value;

		goto check_text;

	case 3: /* resumed with replacement index from type-error or index-error */

		text        = lone_lisp_machine_pop_value(lone, machine);
		index_value = machine->value;

		goto check_index;

	default:
		__builtin_trap();
	}

destructure:

	if (lone_lisp_list_destructure(lone, arguments, 2, &text, &index_value)) {
		/* wrong number of arguments: (code-point-at), (code-point-at "" 0 "extra") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

check_text:

	if (!lone_lisp_is_text(lone, text)) {
		/* text not given: (code-point-at 123 0) */
		lone_lisp_machine_push_value(lone, machine, index_value);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				text
			);
	}

check_index:

	if (!lone_lisp_is_integer(lone, index_value)) {
		/* integer index not given: (code-point-at "" "invalid") */
		lone_lisp_machine_push_value(lone, machine, text);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.type_error,
				index_value
			);
	}

	index = lone_lisp_integer_of(index_value);

	if (index < 0) {
		/* negative indexes not supported: (code-point-at "" -1) */
		lone_lisp_machine_push_value(lone, machine, text);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.index_error,
				index_value
			);
	}

	code_point_count = lone_lisp_text_code_point_count_of(lone, text);

	if ((size_t) index >= code_point_count) {
		/* index past end of text: (code-point-at "" 0) */
		lone_lisp_machine_push_value(lone, machine, text);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.index_error,
				index_value
			);
	}

	bytes = lone_lisp_bytes_of(lone, &text);

	for (i = 0; i < (size_t) index; ++i) {
		decoded = lone_unicode_utf8_decode(bytes);
		bytes.pointer += decoded.bytes_read;
		bytes.count   -= decoded.bytes_read;
	}

	decoded = lone_unicode_utf8_decode(bytes);

	lone_lisp_machine_push_value(lone, machine,
			lone_lisp_integer_create(decoded.code_point));
	return 0;
}

LONE_LISP_PRIMITIVE(text_from_code_point)
{
	struct lone_lisp_value arguments, integer;
	struct lone_unicode_utf8_encode_result encoded;
	lone_lisp_integer code_point;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto destructure;

	case 1: /* resumed with replacement argument list */

		arguments = machine->value;

		if (!lone_lisp_is_list(lone, arguments)) {
			/* cannot destructure */
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.type_error,
					arguments
				);
		}

		goto destructure;

	case 2: /* resumed with replacement integer from type-error or invalid-unicode */

		integer = machine->value;

		goto check_integer;

	default:
		__builtin_trap();
	}

destructure:

	if (lone_lisp_list_destructure(lone, arguments, 1, &integer)) {
		/* wrong number of arguments: (from-code-point), (from-code-point 0 "extra") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

check_integer:

	if (!lone_lisp_is_integer(lone, integer)) {
		/* integer not given: (from-code-point "invalid") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				integer
			);
	}

	code_point = lone_lisp_integer_of(integer);

	if (code_point < 0 || !lone_unicode_is_valid_code_point((lone_u32) code_point)) {
		/* not a valid code point: (from-code-point -1) */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.invalid_unicode,
				integer
			);
	}

	encoded = lone_unicode_utf8_encode((lone_u32) code_point);

	lone_lisp_machine_push_value(lone, machine,
			lone_lisp_text_copy(lone, encoded.bytes, encoded.bytes_written));
	return 0;
}

/* ╭────────────────────────────────────────────────────────────────────────────────╮
   │                                                                                │
   │    (from-bytes b) → text                                                       │
   │                                                                                │
   │    Validate bytes as UTF-8 and copy them into a text value.                    │
   │                                                                                │
   │    Resumable signals:                                                          │
   │        ◦ type-error         if the argument is not a bytes value               │
   │        ◦ invalid-unicode    if the bytes are not valid UTF-8                   │
   │                                                                                │
   ╰────────────────────────────────────────────────────────────────────────────────╯ */

LONE_LISP_PRIMITIVE(text_from_bytes)
{
	struct lone_lisp_value arguments, bytes;
	struct lone_unicode_utf8_validation_result validation;
	struct lone_bytes content;

	switch (step) {
	case 0: /* called with arguments: (bytes) */

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto destructure;

	case 1: /* resumed with new arguments list as above after signal */

		arguments = machine->value;
		goto destructure;

	case 2: /* resumed with new bytes value after signal */

		bytes = machine->value;

		goto check_bytes;

	default:
		__builtin_trap();
	}

destructure:

	if (lone_lisp_list_destructure(lone, arguments, 1, &bytes)) {
		/* wrong number of arguments: (from-bytes), (from-bytes b extra) */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone_lisp_list_is_proper(lone, arguments)
					? lone->symbols.tags.arity_error
					: lone->symbols.tags.type_error,
				arguments
			);
	}

check_bytes:

	if (!lone_lisp_is_bytes(lone, bytes)) {
		/* bytes not given: (from-bytes "text") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				bytes
			);
	}

	content    = lone_lisp_bytes_of(lone, &bytes);
	validation = lone_unicode_utf8_validate(content);

	if (!validation.valid) {
		/* invalid UTF-8: (from-bytes b"\x80") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.invalid_unicode,
				bytes
			);
	}

	lone_lisp_machine_push_value(
		lone,
		machine,
		lone_lisp_text_copy_validated(
			lone,
			content.pointer,
			content.count,
			validation.code_point_count
		)
	);
	return 0;
}

LONE_LISP_PRIMITIVE(text_slice)
{
	struct lone_lisp_value arguments, text, start_value, end_value;
	struct lone_unicode_utf8_decode_result decoded;
	struct lone_bytes bytes;
	unsigned char *slice_start;
	size_t code_point_count, start_index, end_index, i, slice_length;
	lone_lisp_integer index;
	bool has_end;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto parse_arguments;

	case 1: /* resumed with replacement argument list */

		arguments = machine->value;

		if (!lone_lisp_list_is_proper(lone, arguments)) {
			/* cannot parse */
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.type_error,
					arguments
				);
		}

		goto parse_arguments;

	case 2: /* resumed with replacement text from type-error */

		has_end     = lone_lisp_machine_pop_integer(lone, machine);
		end_value   = lone_lisp_machine_pop_value(lone, machine);
		start_value = lone_lisp_machine_pop_value(lone, machine);
		text        = machine->value;

		goto validate_text;

	case 3: /* resumed with replacement start from type-error or index-error */

		has_end     = lone_lisp_machine_pop_integer(lone, machine);
		end_value   = lone_lisp_machine_pop_value(lone, machine);
		text        = lone_lisp_machine_pop_value(lone, machine);
		start_value = machine->value;

		goto validate_start;

	case 4: /* resumed with replacement end from type-error or index-error */

		start_value = lone_lisp_machine_pop_value(lone, machine);
		text        = lone_lisp_machine_pop_value(lone, machine);
		end_value   = machine->value;
		has_end     = true;

		goto validate_end;

	default:
		__builtin_trap();
	}

parse_arguments:

	if (lone_lisp_is_nil(arguments)) {
		/* arguments not given: (slice) */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

	text = lone_lisp_list_first(lone, arguments);
	arguments = lone_lisp_list_rest(lone, arguments);

	if (lone_lisp_is_nil(arguments)) {
		/* start index not given: (slice "") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

	start_value = lone_lisp_list_first(lone, arguments);
	arguments = lone_lisp_list_rest(lone, arguments);

	has_end = !lone_lisp_is_nil(arguments);

	if (has_end) {
		end_value = lone_lisp_list_first(lone, arguments);
		arguments = lone_lisp_list_rest(lone, arguments);

		if (!lone_lisp_is_nil(arguments)) {
			/* too many arguments given: (slice "" 0 1 extra) */
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.arity_error,
					arguments
				);
		}
	} else {
		end_value = lone_lisp_nil();
	}

validate_text:

	if (!lone_lisp_is_text(lone, text)) {
		/* text not given: (slice {}) */
		lone_lisp_machine_push_value(lone, machine, start_value);
		lone_lisp_machine_push_value(lone, machine, end_value);
		lone_lisp_machine_push_integer(lone, machine, has_end);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				text
			);
	}

validate_start:

	if (!lone_lisp_is_integer(lone, start_value)) {
		/* start is not an integer: (slice "" "error") */
		lone_lisp_machine_push_value(lone, machine, text);
		lone_lisp_machine_push_value(lone, machine, end_value);
		lone_lisp_machine_push_integer(lone, machine, has_end);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.type_error,
				start_value
			);
	}

	index = lone_lisp_integer_of(start_value);
	code_point_count = lone_lisp_text_code_point_count_of(lone, text);

	if (index < 0) {
		/* negative indexes not supported: (slice "" -10) */
		lone_lisp_machine_push_value(lone, machine, text);
		lone_lisp_machine_push_value(lone, machine, end_value);
		lone_lisp_machine_push_integer(lone, machine, has_end);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.index_error,
				start_value
			);
	}

	if ((size_t) index > code_point_count) {
		/* start past end of text: (slice "" 1 2) */
		lone_lisp_machine_push_value(lone, machine, text);
		lone_lisp_machine_push_value(lone, machine, end_value);
		lone_lisp_machine_push_integer(lone, machine, has_end);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.index_error,
				start_value
			);
	}

	start_index = (size_t) index;

	if (!has_end) {
		end_index = code_point_count;
		goto build_slice;
	}

validate_end:

	/* case 4 resumes here with start_index and code_point_count unset
	   derive both of them from the already validated start and text   */
	start_index      = (size_t) lone_lisp_integer_of(start_value);
	code_point_count =          lone_lisp_text_code_point_count_of(lone, text);

	if (!lone_lisp_is_integer(lone, end_value)) {
		/* end is not an integer: (slice "" 10 "error") */
		lone_lisp_machine_push_value(lone, machine, text);
		lone_lisp_machine_push_value(lone, machine, start_value);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.type_error,
				end_value
			);
	}

	index = lone_lisp_integer_of(end_value);

	if (index < 0) {
		/* negative indexes not supported: (slice "" 0 -10) */
		lone_lisp_machine_push_value(lone, machine, text);
		lone_lisp_machine_push_value(lone, machine, start_value);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.index_error,
				end_value
			);
	}

	if ((size_t) index > code_point_count) {
		/* end past end of text */
		lone_lisp_machine_push_value(lone, machine, text);
		lone_lisp_machine_push_value(lone, machine, start_value);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.index_error,
				end_value
			);
	}

	end_index = (size_t) index;

	if (end_index < start_index) {
		/* end before start: (slice "" 10 5) */
		lone_lisp_machine_push_value(lone, machine, text);
		lone_lisp_machine_push_value(lone, machine, start_value);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.index_error,
				end_value
			);
	}

build_slice:

	bytes = lone_lisp_bytes_of(lone, &text);

	for (i = 0; i < start_index; ++i) {
		decoded = lone_unicode_utf8_decode(bytes);
		bytes.pointer += decoded.bytes_read;
		bytes.count   -= decoded.bytes_read;
	}

	slice_start = bytes.pointer;
	slice_length = 0;

	for (; i < end_index; ++i) {
		decoded = lone_unicode_utf8_decode(bytes);
		bytes.pointer += decoded.bytes_read;
		bytes.count   -= decoded.bytes_read;
		slice_length  += decoded.bytes_read;
	}

	lone_lisp_machine_push_value(lone, machine,
			lone_lisp_text_copy(lone, slice_start, slice_length));
	return 0;
}
