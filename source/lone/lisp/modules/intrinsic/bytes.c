/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/modules/intrinsic/bytes.h>
#include <lone/lisp/modules/intrinsic/lone.h>

#include <lone/lisp/machine.h>
#include <lone/lisp/machine/stack.h>
#include <lone/lisp/module.h>
#include <lone/lisp/utilities.h>
#include <lone/lisp/heap.h>

#include <lone/memory/allocator.h>
#include <lone/memory/functions.h>

#include <lone/linux.h>

void lone_lisp_modules_intrinsic_bytes_initialize(struct lone_lisp *lone)
{
	struct lone_lisp_function_flags flags;
	struct lone_lisp_value name, module;

	name = lone_lisp_intern_c_string(lone, "bytes");
	module = lone_lisp_module_for_name(lone, name);

	flags = (struct lone_lisp_function_flags) { .evaluate_arguments = true, .evaluate_result = false };

	lone_lisp_module_export_primitive(lone, module, "new",
			"bytes_new", lone_lisp_primitive_bytes_new, module, flags);

	lone_lisp_module_export_primitive(lone, module, "zero?",
			"bytes_is_zero", lone_lisp_primitive_bytes_is_zero, module, flags);

#define LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(sign, bits, endian) \
	lone_lisp_module_export_primitive(lone, module, "read-" #sign #bits #endian, \
			"bytes_read_" #sign #bits #endian, \
			lone_lisp_primitive_bytes_read_##sign##bits##endian, \
			module, flags)

#define LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(sign, bits, endian) \
	lone_lisp_module_export_primitive(lone, module, "write-" #sign #bits #endian, \
			"bytes_write_" #sign #bits #endian, \
			lone_lisp_primitive_bytes_write_##sign##bits##endian, \
			module, flags)

	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 8, /* no endianness */);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 8, /* no endianness */);

	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 8, /* no endianness */);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 8, /* no endianness */);

	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 16, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 16, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 32, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 32, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 64, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 64, /* native endianness */);

	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 16, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 16, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 32, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 32, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 64, /* native endianness */);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 64, /* native endianness */);

	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 16, le);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 16, le);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 32, le);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 32, le);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 64, le);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 64, le);

	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 16, le);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 16, le);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 32, le);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 32, le);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 64, le);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 64, le);

	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 16, be);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 16, be);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 32, be);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 32, be);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(u, 64, be);
	LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE(s, 64, be);

	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 16, be);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 16, be);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 32, be);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 32, be);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(u, 64, be);
	LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE(s, 64, be);

#undef LONE_LISP_EXPORT_BYTES_WRITER_PRIMITIVE
#undef LONE_LISP_EXPORT_BYTES_READER_PRIMITIVE

	lone_lisp_module_export_primitive(lone, module, "append",
			"bytes_append", lone_lisp_primitive_bytes_append, module, flags);

	lone_lisp_module_export_primitive(lone, module, "append-integer",
			"bytes_append_integer", lone_lisp_primitive_bytes_append_integer, module, flags);

	lone_lisp_module_export_primitive(lone, module, "from-text",
			"bytes_from_text", lone_lisp_primitive_bytes_from_text, module, flags);

	lone_lisp_module_export_primitive(lone, module, "slice",
			"bytes_slice", lone_lisp_primitive_bytes_slice, module, flags);

	lone_lisp_module_export_primitive(lone, module, "concatenate",
			"bytes_concatenate", lone_lisp_primitive_bytes_concatenate, module, flags);

	lone_lisp_module_export_primitive(lone, module, "width",
			"bytes_width", lone_lisp_primitive_bytes_width, module, flags);
}

LONE_LISP_PRIMITIVE(bytes_new)
{
	struct lone_lisp_value arguments, count, capacity, cursor;
	lone_lisp_integer count_i, capacity_i;
	bool has_capacity;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto parse;

	case 1: /* resumed with a replacement argument list */

		arguments = machine->value;

		if (!lone_lisp_list_is_proper(lone, arguments)) {
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.type_error,
					arguments
				);
		}

		goto parse;

	case 2: /* resumed with a replacement count */

		has_capacity = (bool) lone_lisp_integer_of(lone_lisp_machine_pop_value(lone, machine));
		capacity = lone_lisp_machine_pop_value(lone, machine);
		count = machine->value;

		goto validate_count;

	case 3: /* resumed with a replacement capacity */

		count = lone_lisp_machine_pop_value(lone, machine);
		capacity = machine->value;

		goto validate_capacity;

	default:
		__builtin_trap();
	}

parse:

	/* accept 1 or 2 arguments: (new count) or (new count capacity) */

	cursor = arguments;

	if (lone_lisp_is_nil(cursor)) {
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

	count = lone_lisp_list_first(lone, cursor);
	cursor = lone_lisp_list_rest(lone, cursor);

	if (!lone_lisp_is_nil(cursor)) {
		capacity = lone_lisp_list_first(lone, cursor);
		cursor = lone_lisp_list_rest(lone, cursor);
		has_capacity = true;
	} else {
		capacity = lone_lisp_nil();
		has_capacity = false;
	}

	if (!lone_lisp_is_nil(cursor)) {
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

validate_count:

	if (!lone_lisp_is_integer(lone, count)) {
		lone_lisp_machine_push_value(lone, machine, capacity);
		lone_lisp_machine_push_integer(lone, machine, (lone_lisp_integer) has_capacity);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				count
			);
	}

	if (lone_lisp_integer_of(count) < 0) {
		lone_lisp_machine_push_value(lone, machine, capacity);
		lone_lisp_machine_push_integer(lone, machine, (lone_lisp_integer) has_capacity);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.range_error,
				count
			);
	}

	if (!has_capacity) {
		lone_lisp_machine_push_value(lone, machine,
				lone_lisp_bytes_create(lone, (size_t) lone_lisp_integer_of(count)));
		return 0;
	}

validate_capacity:

	if (!lone_lisp_is_integer(lone, capacity)) {
		lone_lisp_machine_push_value(lone, machine, count);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.type_error,
				capacity
			);
	}

	count_i = lone_lisp_integer_of(count);

	if (lone_lisp_integer_of(capacity) < count_i) {
		lone_lisp_machine_push_value(lone, machine, count);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.range_error,
				capacity
			);
	}

	capacity_i = lone_lisp_integer_of(capacity);

	lone_lisp_machine_push_value(lone, machine,
			lone_lisp_bytes_create_with_capacity(lone,
				(size_t) count_i, (size_t) capacity_i));
	return 0;
}

LONE_LISP_PRIMITIVE(bytes_is_zero)
{
	struct lone_lisp_value arguments, bytes;
	struct lone_bytes content;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto destructure;

	case 1: /* resumed with a replacement bytes from type-error */

		bytes = machine->value;

		goto validate_bytes;

	case 2: /* resumed with a replacement arguments list from arity-error */

		arguments = machine->value;

		goto destructure;

	default:
		break;
	}

	linux_exit(-1);

destructure:

	if (lone_lisp_list_destructure(lone, arguments, 1, &bytes)) {
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

validate_bytes:

	if (!lone_lisp_is_bytes(lone, bytes)) {
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.type_error,
				bytes
			);
	}

	content = lone_lisp_bytes_of(lone, &bytes);

	lone_lisp_machine_push_value(lone, machine,
			lone_lisp_boolean_for(lone_bytes_is_zero(content)));

	return 0;
}

enum lone_lisp_bytes_integer_type {
	LONE_LISP_BYTES_INTEGER_TYPE_UNKNOWN = 0,
	LONE_LISP_BYTES_INTEGER_TYPE_U8,
	LONE_LISP_BYTES_INTEGER_TYPE_S8,
	LONE_LISP_BYTES_INTEGER_TYPE_U16,
	LONE_LISP_BYTES_INTEGER_TYPE_S16,
	LONE_LISP_BYTES_INTEGER_TYPE_U32,
	LONE_LISP_BYTES_INTEGER_TYPE_S32,
	LONE_LISP_BYTES_INTEGER_TYPE_U64,
	LONE_LISP_BYTES_INTEGER_TYPE_S64,
	LONE_LISP_BYTES_INTEGER_TYPE_U16LE,
	LONE_LISP_BYTES_INTEGER_TYPE_S16LE,
	LONE_LISP_BYTES_INTEGER_TYPE_U32LE,
	LONE_LISP_BYTES_INTEGER_TYPE_S32LE,
	LONE_LISP_BYTES_INTEGER_TYPE_U64LE,
	LONE_LISP_BYTES_INTEGER_TYPE_S64LE,
	LONE_LISP_BYTES_INTEGER_TYPE_U16BE,
	LONE_LISP_BYTES_INTEGER_TYPE_S16BE,
	LONE_LISP_BYTES_INTEGER_TYPE_U32BE,
	LONE_LISP_BYTES_INTEGER_TYPE_S32BE,
	LONE_LISP_BYTES_INTEGER_TYPE_U64BE,
	LONE_LISP_BYTES_INTEGER_TYPE_S64BE,
};

static enum lone_lisp_bytes_integer_type
lone_lisp_bytes_integer_type_for_symbol(struct lone_lisp_value value)
{
	switch (value.tagged) {
	case LONE_LISP_INLINE_SYMBOL_TAGGED_2('u', '8'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U8;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_2('s', '8'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S8;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_3('u', '1', '6'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U16;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_3('s', '1', '6'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S16;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_3('u', '3', '2'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U32;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_3('s', '3', '2'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S32;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_3('u', '6', '4'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U64;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_3('s', '6', '4'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S64;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '1', '6', 'l', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U16LE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '1', '6', 'l', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S16LE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '3', '2', 'l', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U32LE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '3', '2', 'l', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S32LE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '6', '4', 'l', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U64LE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '6', '4', 'l', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S64LE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '1', '6', 'b', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U16BE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '1', '6', 'b', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S16BE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '3', '2', 'b', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U32BE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '3', '2', 'b', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S32BE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '6', '4', 'b', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_U64BE;
	case LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '6', '4', 'b', 'e'):
		return LONE_LISP_BYTES_INTEGER_TYPE_S64BE;
	default:
		return LONE_LISP_BYTES_INTEGER_TYPE_UNKNOWN;
	}
}

static size_t lone_lisp_bytes_integer_type_size(enum lone_lisp_bytes_integer_type type)
{
	switch (type) {
	case LONE_LISP_BYTES_INTEGER_TYPE_U8:
	case LONE_LISP_BYTES_INTEGER_TYPE_S8:
		return 1;
	case LONE_LISP_BYTES_INTEGER_TYPE_U16:
	case LONE_LISP_BYTES_INTEGER_TYPE_S16:
	case LONE_LISP_BYTES_INTEGER_TYPE_U16LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S16LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_U16BE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S16BE:
		return 2;
	case LONE_LISP_BYTES_INTEGER_TYPE_U32:
	case LONE_LISP_BYTES_INTEGER_TYPE_S32:
	case LONE_LISP_BYTES_INTEGER_TYPE_U32LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S32LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_U32BE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S32BE:
		return 4;
	case LONE_LISP_BYTES_INTEGER_TYPE_U64:
	case LONE_LISP_BYTES_INTEGER_TYPE_S64:
	case LONE_LISP_BYTES_INTEGER_TYPE_U64LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S64LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_U64BE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S64BE:
		return 8;
	case LONE_LISP_BYTES_INTEGER_TYPE_UNKNOWN:
		__builtin_trap();
	}

	__builtin_trap();
}

static bool lone_lisp_bytes_integer_type_is_signed(enum lone_lisp_bytes_integer_type type)
{
	switch (type) {
	case LONE_LISP_BYTES_INTEGER_TYPE_U8:
	case LONE_LISP_BYTES_INTEGER_TYPE_U16:
	case LONE_LISP_BYTES_INTEGER_TYPE_U32:
	case LONE_LISP_BYTES_INTEGER_TYPE_U64:
	case LONE_LISP_BYTES_INTEGER_TYPE_U16LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_U32LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_U64LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_U16BE:
	case LONE_LISP_BYTES_INTEGER_TYPE_U32BE:
	case LONE_LISP_BYTES_INTEGER_TYPE_U64BE:
		return false;
	case LONE_LISP_BYTES_INTEGER_TYPE_S8:
	case LONE_LISP_BYTES_INTEGER_TYPE_S16:
	case LONE_LISP_BYTES_INTEGER_TYPE_S32:
	case LONE_LISP_BYTES_INTEGER_TYPE_S64:
	case LONE_LISP_BYTES_INTEGER_TYPE_S16LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S32LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S64LE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S16BE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S32BE:
	case LONE_LISP_BYTES_INTEGER_TYPE_S64BE:
		return true;
	case LONE_LISP_BYTES_INTEGER_TYPE_UNKNOWN:
		__builtin_trap();
	}

	__builtin_trap();
}

static bool lone_lisp_bytes_integer_type_admits(enum lone_lisp_bytes_integer_type type, lone_lisp_integer value)
{
	size_t bits;

	bits = 8 * lone_lisp_bytes_integer_type_size(type);

	if (lone_lisp_bytes_integer_type_is_signed(type)) {
		if (bits == 64) { return true; }
		return    value >= -(1L << (bits - 1))
		       && value <=  (1L << (bits - 1)) - 1;
	} else {
		if (value < 0) { return false; }
		if (bits == 64) { return true; }
		return value <= (1L << bits) - 1;
	}
}

/* caller checks that the value fits and makes room for it */
static void lone_lisp_bytes_write_integer(unsigned char *pointer,
		enum lone_lisp_bytes_integer_type type, lone_lisp_integer value)
{
	switch (type) {
	case LONE_LISP_BYTES_INTEGER_TYPE_U8:
		lone_u8_write(pointer, (lone_u8) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S8:
		lone_s8_write(pointer, (lone_s8) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U16:
		lone_u16_write(pointer, (lone_u16) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S16:
		lone_s16_write(pointer, (lone_s16) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U32:
		lone_u32_write(pointer, (lone_u32) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S32:
		lone_s32_write(pointer, (lone_s32) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U64:
		lone_u64_write(pointer, (lone_u64) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S64:
		lone_s64_write(pointer, (lone_s64) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U16LE:
		lone_u16le_write(pointer, (lone_u16) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S16LE:
		lone_s16le_write(pointer, (lone_s16) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U32LE:
		lone_u32le_write(pointer, (lone_u32) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S32LE:
		lone_s32le_write(pointer, (lone_s32) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U64LE:
		lone_u64le_write(pointer, (lone_u64) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S64LE:
		lone_s64le_write(pointer, (lone_s64) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U16BE:
		lone_u16be_write(pointer, (lone_u16) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S16BE:
		lone_s16be_write(pointer, (lone_s16) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U32BE:
		lone_u32be_write(pointer, (lone_u32) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S32BE:
		lone_s32be_write(pointer, (lone_s32) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_U64BE:
		lone_u64be_write(pointer, (lone_u64) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_S64BE:
		lone_s64be_write(pointer, (lone_s64) value);
		break;
	case LONE_LISP_BYTES_INTEGER_TYPE_UNKNOWN:
		__builtin_trap();
	}
}

static struct lone_lisp_value lone_lisp_bytes_grow_error_tag(struct lone_lisp *lone,
		enum lone_lisp_bytes_grow_result result)
{
	switch (result) {
	case LONE_LISP_BYTES_GROW_TYPE_ERROR:
		return lone->symbols.tags.type_error;
	case LONE_LISP_BYTES_GROW_FROZEN:
		return lone->symbols.tags.frozen_error;
	case LONE_LISP_BYTES_GROW_FOREIGN_MEMORY:
		return lone->symbols.tags.foreign_memory_error;
	case LONE_LISP_BYTES_GROW_OVERFLOW:
		return lone->symbols.tags.integer_overflow;
	case LONE_LISP_BYTES_GROW_SUCCESSFUL:
		__builtin_trap();
	}

	__builtin_trap();
}

/* grow target by size bytes and point destination at the old end
 * caller is supposed to simply copy the data to the destination
 * all the other bookkeeping is encapsulated into this function
 */
static enum lone_lisp_bytes_grow_result
lone_lisp_bytes_prepare_to_append(struct lone_lisp *lone, struct lone_lisp_value target,
		size_t size, unsigned char **destination)
{
	enum lone_lisp_bytes_grow_result result;
	struct lone_bytes *buffer;

	result = lone_lisp_bytes_grow(lone, target, size);
	if (result) { return result; }

	buffer = &lone_lisp_heap_value_of(lone, target)->as.bytes.data;
	*destination = buffer->pointer + buffer->count;
	buffer->count += size;
	buffer->pointer[buffer->count] = '\0';

	return LONE_LISP_BYTES_GROW_SUCCESSFUL;
}

/* ╭────────────────────────────────────────────────────────────────────────────────╮
   │                                                                                │
   │    (append target source)                                                      │
   │                                                                                │
   │    Copy the underlying bytes of a text, symbol or bytes value                  │
   │    to the end of the target bytes value, modifying it in place.                │
   │    Grows the target's capacity if necessary and then returns                   │
   │    the target.                                                                 │
   │                                                                                │
   ╰────────────────────────────────────────────────────────────────────────────────╯ */

LONE_LISP_PRIMITIVE(bytes_append)
{
	struct lone_lisp_value arguments, target, source;
	enum lone_lisp_bytes_grow_result result;
	unsigned char *destination;
	size_t size;

	switch (step) {
	case 0: /* called with arguments: (target source) */

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto parse;

	case 1: /* resumed with new arguments list as above after signal */

		arguments = machine->value;

		goto parse;

	case 2: /* resumed with new target after signal */

		source = lone_lisp_machine_pop_value(lone, machine);
		target = machine->value;

		goto validate_target;

	case 3: /* resumed with new source after signal */

		target = lone_lisp_machine_pop_value(lone, machine);
		source = machine->value;

		goto validate_source;

	default:
		__builtin_trap();
	}

parse:

	if (lone_lisp_list_destructure(lone, arguments, 2, &target, &source)) {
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

validate_target:

	if (!lone_lisp_is_bytes(lone, target)) {
		lone_lisp_machine_push_value(lone, machine, source);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				target
			);
	}

validate_source:

	if (!lone_lisp_has_bytes(lone, source)) {
		lone_lisp_machine_push_value(lone, machine, target);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.type_error,
				source
			);
	}

	size = lone_lisp_bytes_of(lone, &source).count;
	result = lone_lisp_bytes_prepare_to_append(lone, target, size, &destination);

	if (result) {
		lone_lisp_machine_push_value(lone, machine, source);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone_lisp_bytes_grow_error_tag(lone, result),
				target
			);
	}

	/* in case of (append b b) source may have moved and count doubled
	   fetch the current pointer and copy only the original byte count */
	lone_memory_move(lone_lisp_bytes_of(lone, &source).pointer, destination, size);

	lone_lisp_machine_push_value(lone, machine, target);
	return 0;
}

/* ╭────────────────────────────────────────────────────────────────────────────────╮
   │                                                                                │
   │    (append-integer target type value)                                          │
   │                                                                                │
   │    Encode an integer as bytes with the specified format and append it          │
   │    to the target bytes value. Grow the target as needed and then return it.    │
   │                                                                                │
   ╰────────────────────────────────────────────────────────────────────────────────╯ */

LONE_LISP_PRIMITIVE(bytes_append_integer)
{
	struct lone_lisp_value arguments, target, type, value;
	enum lone_lisp_bytes_grow_result result;
	enum lone_lisp_bytes_integer_type type_id;
	unsigned char *destination;
	size_t size;

	switch (step) {
	case 0: /* called with arguments: (target type value) */

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto parse;

	case 1: /* resumed with new arguments list as above after signal */

		arguments = machine->value;

		goto parse;

	case 2: /* resumed with new target after signal */

		value = lone_lisp_machine_pop_value(lone, machine);
		type = lone_lisp_machine_pop_value(lone, machine);
		target = machine->value;

		goto validate_target;

	case 3: /* resumed with new integer type after signal */

		value = lone_lisp_machine_pop_value(lone, machine);
		target = lone_lisp_machine_pop_value(lone, machine);
		type = machine->value;

		goto validate_type;

	case 4: /* resumed with new integer value after signal */

		type = lone_lisp_machine_pop_value(lone, machine);
		target = lone_lisp_machine_pop_value(lone, machine);
		value = machine->value;

		type_id = lone_lisp_bytes_integer_type_for_symbol(type);
		if (type_id == LONE_LISP_BYTES_INTEGER_TYPE_UNKNOWN) { __builtin_trap(); }

		goto validate_value;

	default:
		__builtin_trap();
	}

parse:

	if (lone_lisp_list_destructure(lone, arguments, 3, &target, &type, &value)) {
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

validate_target:

	if (!lone_lisp_is_bytes(lone, target)) {
		lone_lisp_machine_push_value(lone, machine, type);
		lone_lisp_machine_push_value(lone, machine, value);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				target
			);
	}

validate_type:

	type_id = lone_lisp_bytes_integer_type_for_symbol(type);

	if (type_id == LONE_LISP_BYTES_INTEGER_TYPE_UNKNOWN) {
		lone_lisp_machine_push_value(lone, machine, target);
		lone_lisp_machine_push_value(lone, machine, value);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.type_error,
				type
			);
	}

validate_value:

	if (!lone_lisp_is_integer(lone, value)) {
		lone_lisp_machine_push_value(lone, machine, target);
		lone_lisp_machine_push_value(lone, machine, type);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.type_error,
				value
			);
	}

	if (!lone_lisp_bytes_integer_type_admits(type_id, lone_lisp_integer_of(value))) {
		lone_lisp_machine_push_value(lone, machine, target);
		lone_lisp_machine_push_value(lone, machine, type);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.range_error,
				value
			);
	}

	size = lone_lisp_bytes_integer_type_size(type_id);
	result = lone_lisp_bytes_prepare_to_append(lone, target, size, &destination);

	if (result) {
		lone_lisp_machine_push_value(lone, machine, type);
		lone_lisp_machine_push_value(lone, machine, value);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone_lisp_bytes_grow_error_tag(lone, result),
				target
			);
	}

	lone_lisp_bytes_write_integer(destination, type_id, lone_lisp_integer_of(value));

	lone_lisp_machine_push_value(lone, machine, target);
	return 0;
}

#define LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_8(sign)
#define LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_16(sign)
#define LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_32(sign)

#define LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_64(sign)                                            \
	if (LONE_LISP_BYTES_INTEGER_OVERFLOW_CHECK_64_##sign) {                                    \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				4,                                                                 \
				lone->symbols.tags.integer_overflow,                               \
				offset                                                             \
			);                                                                         \
	}

#define LONE_LISP_BYTES_INTEGER_OVERFLOW_CHECK_64_u \
	(actual > (lone_u64) LONE_LISP_INTEGER_MAX)

#define LONE_LISP_BYTES_INTEGER_OVERFLOW_CHECK_64_s \
	(actual < LONE_LISP_INTEGER_MIN || actual > LONE_LISP_INTEGER_MAX)

/* The writer's truncation round-trip catches values that don't fit the target type
 * but the cast is the identity at 64 bits, so a negative input survives untruncated
 * and silently becomes its unsigned bit pattern. The negative guard is required for
 * u64 specifically. For u8/u16/u32 it is redundant with the round trip but harmless.
 * The signed writers admit any in-range lone integer.
 */
#define LONE_LISP_BYTES_VALUE_NEGATIVE_GUARD_u (raw) < 0 ||
#define LONE_LISP_BYTES_VALUE_NEGATIVE_GUARD_s

#define LONE_LISP_BYTES_READER_PRIMITIVE(sign, bits, endian)                                       \
LONE_LISP_PRIMITIVE(bytes_read_##sign##bits##endian)                                               \
{                                                                                                  \
	struct lone_lisp_value arguments, bytes, offset;                                           \
	struct lone_optional_##sign##bits read;                                                    \
	lone_##sign##bits actual;                                                                  \
                                                                                                   \
	switch (step) {                                                                            \
	case 0:                                                                                    \
                                                                                                   \
		arguments = lone_lisp_machine_pop_value(lone, machine);                            \
                                                                                                   \
		goto destructure;                                                                  \
                                                                                                   \
	case 1: /* resumed with a replacement arguments list from arity-error */                   \
                                                                                                   \
		arguments = machine->value;                                                        \
                                                                                                   \
		goto destructure;                                                                  \
                                                                                                   \
	case 2: /* resumed with a replacement bytes from type-error */                             \
                                                                                                   \
		bytes = machine->value;                                                            \
		offset = lone_lisp_machine_pop_value(lone, machine);                               \
                                                                                                   \
		goto validate_bytes;                                                               \
                                                                                                   \
	case 3: /* resumed with a replacement offset from type-error */                            \
                                                                                                   \
		offset = machine->value;                                                           \
		bytes = lone_lisp_machine_pop_value(lone, machine);                                \
                                                                                                   \
		goto validate_offset_type;                                                         \
                                                                                                   \
	case 4: /* resumed with a replacement offset from index-error or integer-overflow */       \
                                                                                                   \
		offset = machine->value;                                                           \
		bytes = lone_lisp_machine_pop_value(lone, machine);                                \
                                                                                                   \
		goto validate_offset_range;                                                        \
                                                                                                   \
	default:                                                                                   \
		break;                                                                             \
	}                                                                                          \
                                                                                                   \
	linux_exit(-1);                                                                            \
                                                                                                   \
destructure:                                                                                       \
                                                                                                   \
	if (lone_lisp_list_destructure(lone, arguments, 2, &bytes, &offset)) {                     \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				1,                                                                 \
				lone->symbols.tags.arity_error,                                    \
				arguments                                                          \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
validate_bytes:                                                                                    \
                                                                                                   \
	if (!lone_lisp_is_bytes(lone, bytes)) {                                                    \
		lone_lisp_machine_push_value(lone, machine, offset);                               \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				2,                                                                 \
				lone->symbols.tags.type_error,                                     \
				bytes                                                              \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
validate_offset_type:                                                                              \
                                                                                                   \
	if (!lone_lisp_is_integer(lone, offset)) {                                                 \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				3,                                                                 \
				lone->symbols.tags.type_error,                                     \
				offset                                                             \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
validate_offset_range:                                                                             \
                                                                                                   \
	if (lone_lisp_integer_of(offset) < 0) {                                                    \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				4,                                                                 \
				lone->symbols.tags.index_error,                                    \
				offset                                                             \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
	read = lone_bytes_read_##sign##bits##endian(                                               \
		lone_lisp_bytes_of(lone, &bytes),                                                  \
		lone_lisp_integer_of(offset)                                                       \
	);                                                                                         \
                                                                                                   \
	if (!read.present) {                                                                       \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				4,                                                                 \
				lone->symbols.tags.index_error,                                    \
				offset                                                             \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
	actual = read.value;                                                                       \
                                                                                                   \
	LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_##bits(sign)                                        \
                                                                                                   \
	lone_lisp_machine_push_value(lone, machine, lone_lisp_integer_create(actual));             \
	return 0;                                                                                  \
}

#define LONE_LISP_BYTES_WRITER_PRIMITIVE(sign, bits, endian)                                       \
LONE_LISP_PRIMITIVE(bytes_write_##sign##bits##endian)                                              \
{                                                                                                  \
	struct lone_lisp_value arguments, bytes, offset, value;                                    \
	lone_lisp_integer raw;                                                                     \
	lone_##sign##bits integer;                                                                 \
	bool success;                                                                              \
                                                                                                   \
	switch (step) {                                                                            \
	case 0:                                                                                    \
                                                                                                   \
		arguments = lone_lisp_machine_pop_value(lone, machine);                            \
                                                                                                   \
		goto destructure;                                                                  \
                                                                                                   \
	case 1: /* resumed with a replacement arguments list from arity-error */                   \
                                                                                                   \
		arguments = machine->value;                                                        \
                                                                                                   \
		goto destructure;                                                                  \
                                                                                                   \
	case 2: /* resumed with a replacement bytes from type-error or frozen-error */             \
                                                                                                   \
		bytes = machine->value;                                                            \
		value = lone_lisp_machine_pop_value(lone, machine);                                \
		offset = lone_lisp_machine_pop_value(lone, machine);                               \
                                                                                                   \
		goto validate_bytes;                                                               \
                                                                                                   \
	case 3: /* resumed with a replacement offset from type-error */                            \
                                                                                                   \
		offset = machine->value;                                                           \
		value = lone_lisp_machine_pop_value(lone, machine);                                \
		bytes = lone_lisp_machine_pop_value(lone, machine);                                \
                                                                                                   \
		goto validate_offset_type;                                                         \
                                                                                                   \
	case 4: /* resumed with a replacement value from type-error */                             \
                                                                                                   \
		value = machine->value;                                                            \
		offset = lone_lisp_machine_pop_value(lone, machine);                               \
		bytes = lone_lisp_machine_pop_value(lone, machine);                                \
                                                                                                   \
		goto validate_value_type;                                                          \
                                                                                                   \
	case 5: /* resumed with a replacement offset from index-error */                           \
                                                                                                   \
		offset = machine->value;                                                           \
		value = lone_lisp_machine_pop_value(lone, machine);                                \
		bytes = lone_lisp_machine_pop_value(lone, machine);                                \
                                                                                                   \
		goto validate_offset_range;                                                        \
                                                                                                   \
	case 6: /* resumed with a replacement value from range-error */                            \
                                                                                                   \
		value = machine->value;                                                            \
		offset = lone_lisp_machine_pop_value(lone, machine);                               \
		bytes = lone_lisp_machine_pop_value(lone, machine);                                \
                                                                                                   \
		goto validate_value_range;                                                         \
                                                                                                   \
	default:                                                                                   \
		break;                                                                             \
	}                                                                                          \
                                                                                                   \
	linux_exit(-1);                                                                            \
                                                                                                   \
destructure:                                                                                       \
                                                                                                   \
	if (lone_lisp_list_destructure(lone, arguments, 3, &bytes, &offset, &value)) {             \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				1,                                                                 \
				lone->symbols.tags.arity_error,                                    \
				arguments                                                          \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
validate_bytes:                                                                                    \
                                                                                                   \
	if (!lone_lisp_is_bytes(lone, bytes)) {                                                    \
		lone_lisp_machine_push_value(lone, machine, offset);                               \
		lone_lisp_machine_push_value(lone, machine, value);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				2,                                                                 \
				lone->symbols.tags.type_error,                                     \
				bytes                                                              \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
validate_offset_type:                                                                              \
                                                                                                   \
	if (!lone_lisp_is_integer(lone, offset)) {                                                 \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		lone_lisp_machine_push_value(lone, machine, value);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				3,                                                                 \
				lone->symbols.tags.type_error,                                     \
				offset                                                             \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
validate_value_type:                                                                               \
                                                                                                   \
	if (!lone_lisp_is_integer(lone, value)) {                                                  \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		lone_lisp_machine_push_value(lone, machine, offset);                               \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				4,                                                                 \
				lone->symbols.tags.type_error,                                     \
				value                                                              \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
validate_offset_range:                                                                             \
                                                                                                   \
	if (lone_lisp_integer_of(offset) < 0) {                                                    \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		lone_lisp_machine_push_value(lone, machine, value);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				5,                                                                 \
				lone->symbols.tags.index_error,                                    \
				offset                                                             \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
validate_value_range:                                                                              \
                                                                                                   \
	raw = lone_lisp_integer_of(value);                                                         \
	/* Narrowing cast: well-defined for unsigned types (modular reduction).                    \
	 * For signed types, GCC and Clang both guarantee truncation semantics                     \
	 * which makes the round-trip equality check below a correct range test. */                \
	integer = (lone_##sign##bits) raw;                                                         \
                                                                                                   \
	if (LONE_LISP_BYTES_VALUE_NEGATIVE_GUARD_##sign                                            \
			(lone_lisp_integer) integer != raw) {                                      \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		lone_lisp_machine_push_value(lone, machine, offset);                               \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				6,                                                                 \
				lone->symbols.tags.range_error,                                    \
				value                                                              \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
	if (lone_lisp_is_frozen(lone, bytes)) {                                                    \
		lone_lisp_machine_push_value(lone, machine, offset);                               \
		lone_lisp_machine_push_value(lone, machine, value);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				2,                                                                 \
				lone->symbols.tags.frozen_error,                                   \
				bytes                                                              \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
	success = lone_bytes_write_##sign##bits##endian(                                           \
		lone_lisp_heap_value_of(lone, bytes)->as.bytes.data,                               \
		lone_lisp_integer_of(offset),                                                      \
		integer                                                                            \
	);                                                                                         \
                                                                                                   \
	if (!success) {                                                                            \
		lone_lisp_machine_push_value(lone, machine, bytes);                                \
		lone_lisp_machine_push_value(lone, machine, value);                                \
		return                                                                             \
			lone_lisp_signal_emit(                                                     \
				lone,                                                              \
				machine,                                                           \
				5,                                                                 \
				lone->symbols.tags.index_error,                                    \
				offset                                                             \
			);                                                                         \
	}                                                                                          \
                                                                                                   \
	lone_lisp_machine_push_value(lone, machine, lone_lisp_integer_create(integer));            \
	return 0;                                                                                  \
}

LONE_LISP_BYTES_READER_PRIMITIVE(u, 8, /* no endianness */)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 8, /* no endianness */)

LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 8, /* no endianness */)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 8, /* no endianness */)

LONE_LISP_BYTES_READER_PRIMITIVE(u, 16, /* native endianness */)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 16, /* native endianness */)
LONE_LISP_BYTES_READER_PRIMITIVE(u, 32, /* native endianness */)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 32, /* native endianness */)
LONE_LISP_BYTES_READER_PRIMITIVE(u, 64, /* native endianness */)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 64, /* native endianness */)

LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 16, /* native endianness */)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 16, /* native endianness */)
LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 32, /* native endianness */)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 32, /* native endianness */)
LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 64, /* native endianness */)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 64, /* native endianness */)

LONE_LISP_BYTES_READER_PRIMITIVE(u, 16, le)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 16, le)
LONE_LISP_BYTES_READER_PRIMITIVE(u, 32, le)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 32, le)
LONE_LISP_BYTES_READER_PRIMITIVE(u, 64, le)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 64, le)

LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 16, le)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 16, le)
LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 32, le)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 32, le)
LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 64, le)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 64, le)

LONE_LISP_BYTES_READER_PRIMITIVE(u, 16, be)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 16, be)
LONE_LISP_BYTES_READER_PRIMITIVE(u, 32, be)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 32, be)
LONE_LISP_BYTES_READER_PRIMITIVE(u, 64, be)
LONE_LISP_BYTES_READER_PRIMITIVE(s, 64, be)

LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 16, be)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 16, be)
LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 32, be)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 32, be)
LONE_LISP_BYTES_WRITER_PRIMITIVE(u, 64, be)
LONE_LISP_BYTES_WRITER_PRIMITIVE(s, 64, be)

#undef LONE_LISP_BYTES_WRITER_PRIMITIVE
#undef LONE_LISP_BYTES_READER_PRIMITIVE

#undef LONE_LISP_BYTES_INTEGER_OVERFLOW_CHECK_64_s
#undef LONE_LISP_BYTES_INTEGER_OVERFLOW_CHECK_64_u

#undef LONE_LISP_BYTES_VALUE_NEGATIVE_GUARD_s
#undef LONE_LISP_BYTES_VALUE_NEGATIVE_GUARD_u

#undef LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_64
#undef LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_32
#undef LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_16
#undef LONE_LISP_BYTES_INTEGER_OVERFLOW_GUARD_8

/* ╭────────────────────────────────────────────────────────────────────────────────╮
   │                                                                                │
   │    (from-text text) → bytes                                                    │
   │                                                                                │
   │    Copy the UTF-8 bytes of a text into a new bytes value.                      │
   │    The result is always a mutable, growable bytes value,                       │
   │    even if the contents would fit inline.                                      │
   │                                                                                │
   ╰────────────────────────────────────────────────────────────────────────────────╯ */

LONE_LISP_PRIMITIVE(bytes_from_text)
{
	struct lone_lisp_value arguments, text;
	struct lone_bytes content;

	switch (step) {
	case 0: /* called with arguments: (text) */

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto parse;

	case 1: /* resumed with new arguments list as above after signal */

		arguments = machine->value;

		goto parse;

	case 2: /* resumed with new text after signal */

		text = machine->value;

		goto validate_text;

	default:
		__builtin_trap();
	}

parse:

	if (lone_lisp_list_destructure(lone, arguments, 1, &text)) {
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

validate_text:

	if (!lone_lisp_is_text(lone, text)) {
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				text
			);
	}

	content = lone_lisp_bytes_of(lone, &text);

	lone_lisp_machine_push_value(lone, machine,
			lone_lisp_bytes_copy_to_growable(lone, content));
	return 0;
}

/* ╭────────────────────────────────────────────────────────────────────────────────╮
   │                                                                                │
   │    (slice bytes start)     → bytes                                             │
   │    (slice bytes start end) → bytes                                             │
   │                                                                                │
   │    Copy the byte range [start, end) into a new lone bytes value.               │
   │    Indices are byte offsets. End is the bytes count if not specified.          │
   │    Both indices must lie in [0, count] with start <= end.                      │
   │    The result is a mutable, growable bytes value.                              │
   │                                                                                │
   ╰────────────────────────────────────────────────────────────────────────────────╯ */

LONE_LISP_PRIMITIVE(bytes_slice)
{
	struct lone_lisp_value arguments, bytes, start, end;
	struct lone_bytes content, slice;
	size_t start_index, end_index;
	lone_lisp_integer index;
	bool has_end;

	switch (step) {
	case 0: /* called with arguments: (bytes start), (bytes start end) */

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto parse;

	case 1: /* resumed with new arguments list as above after signal */

		arguments = machine->value;

		goto parse;

	case 2: /* resumed with new bytes after signal */

		has_end = lone_lisp_machine_pop_integer(lone, machine);
		end     = lone_lisp_machine_pop_value(lone, machine);
		start   = lone_lisp_machine_pop_value(lone, machine);
		bytes   = machine->value;

		goto validate_bytes;

	case 3: /* resumed with new start index after signal */

		has_end = lone_lisp_machine_pop_integer(lone, machine);
		end     = lone_lisp_machine_pop_value(lone, machine);
		bytes   = lone_lisp_machine_pop_value(lone, machine);
		start   = machine->value;

		goto validate_start;

	case 4: /* resumed with new end index after signal */

		start   = lone_lisp_machine_pop_value(lone, machine);
		bytes   = lone_lisp_machine_pop_value(lone, machine);
		end     = machine->value;

		start_index = (size_t) lone_lisp_integer_of(start);
		content     = lone_lisp_bytes_of(lone, &bytes);

		goto validate_end;

	default:
		__builtin_trap();
	}

parse:

	if (!lone_lisp_list_destructure(lone, arguments, 2, &bytes, &start)) {
		has_end = false;
		end = lone_lisp_nil();
		goto validate_bytes;
	}

	if (!lone_lisp_list_destructure(lone, arguments, 3, &bytes, &start, &end)) {
		has_end = true;
		goto validate_bytes;
	}

	/* wrong number of arguments: (slice b), (slice b 0 1 extra) */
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

validate_bytes:

	if (!lone_lisp_is_bytes(lone, bytes)) {
		/* bytes not given: (slice {} 0 1) */
		lone_lisp_machine_push_value(lone, machine, start);
		lone_lisp_machine_push_value(lone, machine, end);
		lone_lisp_machine_push_integer(lone, machine, has_end);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				bytes
			);
	}

validate_start:

	if (!lone_lisp_is_integer(lone, start)) {
		/* start is not an integer: (slice b "x") */
		lone_lisp_machine_push_value(lone, machine, bytes);
		lone_lisp_machine_push_value(lone, machine, end);
		lone_lisp_machine_push_integer(lone, machine, has_end);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.type_error,
				start
			);
	}

	index   = lone_lisp_integer_of(start);
	content = lone_lisp_bytes_of(lone, &bytes);

	if (index < 0) {
		/* negative indexes not supported: (slice b -1) */
		lone_lisp_machine_push_value(lone, machine, bytes);
		lone_lisp_machine_push_value(lone, machine, end);
		lone_lisp_machine_push_integer(lone, machine, has_end);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.index_error,
				start
			);
	}

	if ((size_t) index > content.count) {
		/* start past end of bytes: (slice b 10), count < 10 */
		lone_lisp_machine_push_value(lone, machine, bytes);
		lone_lisp_machine_push_value(lone, machine, end);
		lone_lisp_machine_push_integer(lone, machine, has_end);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.index_error,
				start
			);
	}

	start_index = (size_t) index;

	if (!has_end) {
		end_index = content.count;
		goto build_slice;
	}

validate_end:

	if (!lone_lisp_is_integer(lone, end)) {
		/* end is not an integer: (slice b 0 "x") */
		lone_lisp_machine_push_value(lone, machine, bytes);
		lone_lisp_machine_push_value(lone, machine, start);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.type_error,
				end
			);
	}

	index = lone_lisp_integer_of(end);

	if (index < 0) {
		/* negative indexes not supported: (slice b 0 -1) */
		lone_lisp_machine_push_value(lone, machine, bytes);
		lone_lisp_machine_push_value(lone, machine, start);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.index_error,
				end
			);
	}

	if ((size_t) index > content.count) {
		/* end past end of bytes: (slice b"data" 0 10) */
		lone_lisp_machine_push_value(lone, machine, bytes);
		lone_lisp_machine_push_value(lone, machine, start);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.index_error,
				end
			);
	}

	end_index = (size_t) index;

	if (end_index < start_index) {
		/* end before start: (slice b 5 2) */
		lone_lisp_machine_push_value(lone, machine, bytes);
		lone_lisp_machine_push_value(lone, machine, start);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				4,
				lone->symbols.tags.index_error,
				end
			);
	}

build_slice:

	slice = (struct lone_bytes) {
		.count   = end_index - start_index,
		.pointer = content.pointer + start_index
	};

	lone_lisp_machine_push_value(lone, machine, lone_lisp_bytes_copy_to_growable(lone, slice));
	return 0;
}

/* ╭────────────────────────────────────────────────────────────────────────────────╮
   │                                                                                │
   │    (concatenate ...) → bytes                                                   │
   │                                                                                │
   │    Join zero or more bytes values into a single                                │
   │    mutable, growable lone bytes value.                                         │
   │                                                                                │
   ╰────────────────────────────────────────────────────────────────────────────────╯ */

LONE_LISP_PRIMITIVE(bytes_concatenate)
{
	struct lone_lisp_value arguments, bytes;

	arguments = lone_lisp_machine_pop_value(lone, machine);

	bytes = lone_lisp_bytes_transfer_bytes(
		lone,
		lone_lisp_concatenate(lone, arguments, lone_lisp_is_bytes),
		true
	);

	lone_lisp_machine_push_value(lone, machine, bytes);
	return 0;
}

/* ╭────────────────────────────────────────────────────────────────────────────────╮
   │                                                                                │
   │    (width type) → integer                                                      │
   │                                                                                │
   │    Return the number of bytes needed to encode a scalar of the given type.     │
   │    For example, (width 'u16be) returns 2.                                      │
   │                                                                                │
   │    Resumable signals:                                                          │
   │        ◦ arity-error    if given too few or too many arguments                 │
   │        ◦ type-error     if the argument list is improper                       │
   │                         if the argument is not a supported integer type        │
   │                                                                                │
   ╰────────────────────────────────────────────────────────────────────────────────╯ */

LONE_LISP_PRIMITIVE(bytes_width)
{
	struct lone_lisp_value arguments, type;
	enum lone_lisp_bytes_integer_type type_id;

	switch (step) {
	case 0: /* called with arguments: (type) */

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto parse;

	case 1: /* resumed with new arguments list as above after signal */

		arguments = machine->value;

		goto parse;

	case 2: /* resumed with new integer type after signal */

		type = machine->value;

		goto validate_type;

	default:
		__builtin_trap();
	}

parse:

	if (lone_lisp_list_destructure(lone, arguments, 1, &type)) {
		/* wrong number of arguments: (width), (width 'u8 'u16) */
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

validate_type:

	type_id = lone_lisp_bytes_integer_type_for_symbol(type);

	if (type_id == LONE_LISP_BYTES_INTEGER_TYPE_UNKNOWN) {
		/* unknown integer type: (width 'u17le), (width b"asd") */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				type
			);
	}

	lone_lisp_machine_push_value(
		lone,
		machine,
		lone_lisp_integer_create(
			(lone_lisp_integer) lone_lisp_bytes_integer_type_size(type_id)
		)
	);
	return 0;
}
