/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/types.h>
#include <lone/lisp/heap.h>
#include <lone/lisp/utilities.h>

#include <lone/memory/allocator.h>
#include <lone/memory/functions.h>

struct lone_lisp_value lone_lisp_bytes_transfer(struct lone_lisp *lone,
		unsigned char *pointer, size_t count,
		bool should_deallocate)
{
	struct lone_lisp_heap_value *actual;

	if (count <= LONE_LISP_INLINE_MAX_LENGTH && !should_deallocate) {
		return lone_lisp_inline_bytes_create(pointer, count);
	}

	actual = lone_lisp_heap_allocate_value(lone);
	actual->as.bytes.capacity = count;
	return lone_lisp_buffer_transfer(lone, actual, &actual->as.bytes.data,
			pointer, count, should_deallocate, LONE_LISP_TAG_BYTES);
}

struct lone_lisp_value lone_lisp_bytes_transfer_bytes(struct lone_lisp *lone,
		struct lone_bytes bytes, bool should_deallocate)
{
	return lone_lisp_bytes_transfer(lone, bytes.pointer, bytes.count, should_deallocate);
}

struct lone_lisp_value lone_lisp_bytes_copy(struct lone_lisp *lone, unsigned char *pointer, size_t count)
{
	struct lone_lisp_heap_value *actual;

	if (count <= LONE_LISP_INLINE_MAX_LENGTH) {
		return lone_lisp_inline_bytes_create(pointer, count);
	}

	actual = lone_lisp_heap_allocate_value(lone);
	actual->as.bytes.capacity = count;
	return lone_lisp_buffer_copy(lone, actual, &actual->as.bytes.data,
			pointer, count, LONE_LISP_TAG_BYTES);
}

enum lone_lisp_bytes_grow_result
lone_lisp_bytes_grow(struct lone_lisp *lone, struct lone_lisp_value bytes, size_t more)
{
	size_t count, needed, allocation, capacity, new_capacity;
	struct lone_lisp_heap_value *actual;
	unsigned char *new_pointer;

	if (!lone_lisp_is_bytes(lone, bytes)) { return LONE_LISP_BYTES_GROW_TYPE_ERROR; }
	if (lone_lisp_is_inline_bytes(bytes))  { return LONE_LISP_BYTES_GROW_FROZEN; }

	actual = lone_lisp_heap_value_of(lone, bytes);

	if (!actual->should_deallocate_bytes) { return LONE_LISP_BYTES_GROW_FOREIGN_MEMORY; }
	if (actual->frozen)                   { return LONE_LISP_BYTES_GROW_FROZEN; }

	/* cached hash implies a frozen value
	   so the trap should never be reached */
	if (actual->hash_cached) { __builtin_trap(); }

	count    = actual->as.bytes.data.count;
	capacity = actual->as.bytes.capacity;

	if (__builtin_add_overflow(count, more, &needed)) { return LONE_LISP_BYTES_GROW_OVERFLOW; }

	if (needed <= capacity) { return LONE_LISP_BYTES_GROW_SUCCESSFUL; }

	/* double capacity and then ensure at least needed bytes */
	if (__builtin_mul_overflow(capacity, (size_t) 2, &new_capacity) || new_capacity < needed) {
		new_capacity = needed;
	}

	if (__builtin_add_overflow(new_capacity, (size_t) 1, &allocation)) { return LONE_LISP_BYTES_GROW_OVERFLOW; }

	new_pointer = lone_memory_reallocate(
		lone->system,
		actual->as.bytes.data.pointer,
		capacity + 1, 1,
		allocation, 1,
		1,
		LONE_MEMORY_ALLOCATION_FLAGS_NONE
	);

	actual->as.bytes.data.pointer = new_pointer;
	actual->as.bytes.capacity     = new_capacity;

	/* rewrite the NUL at the logical end */
	new_pointer[count] = '\0';

	return LONE_LISP_BYTES_GROW_SUCCESSFUL;
}

void lone_lisp_bytes_shrink_to_fit(struct lone_lisp *lone, struct lone_lisp_value bytes)
{
	struct lone_lisp_heap_value *actual;
	unsigned char *new_pointer;
	size_t count, capacity;

	if (!lone_lisp_is_bytes(lone, bytes)) { return; }
	if (lone_lisp_is_inline_bytes(bytes)) { return; }

	actual = lone_lisp_heap_value_of(lone, bytes);

	if (!actual->should_deallocate_bytes) { return; }

	count    = actual->as.bytes.data.count;
	capacity = actual->as.bytes.capacity;

	if (capacity == count) { return; }

	new_pointer = lone_memory_reallocate(
		lone->system,
		actual->as.bytes.data.pointer,
		capacity + 1, 1,
		count + 1, 1,
		1,
		LONE_MEMORY_ALLOCATION_FLAGS_NONE
	);

	actual->as.bytes.data.pointer = new_pointer;
	actual->as.bytes.capacity     = count;
	new_pointer[count]            = '\0';
}

struct lone_lisp_value lone_lisp_bytes_create(struct lone_lisp *lone, size_t count)
{
	return lone_lisp_bytes_create_with_capacity(lone, count, count);
}

struct lone_lisp_value lone_lisp_bytes_create_with_capacity(struct lone_lisp *lone,
		size_t count, size_t capacity)
{
	struct lone_lisp_heap_value *actual;
	unsigned char *pointer;

	pointer = lone_memory_allocate(lone->system, capacity + 1, 1, 1, LONE_MEMORY_ALLOCATION_FLAGS_NONE);

	actual = lone_lisp_heap_allocate_value(lone);
	actual->as.bytes.capacity = capacity;

	return lone_lisp_buffer_transfer(
		lone,
		actual,
		&actual->as.bytes.data,
		pointer,
		count,
		true,
		LONE_LISP_TAG_BYTES
	);
}

struct lone_lisp_value lone_lisp_bytes_copy_to_growable(struct lone_lisp *lone, struct lone_bytes bytes)
{
	struct lone_lisp_value value;
	struct lone_bytes new;

	value = lone_lisp_bytes_create(lone, bytes.count);
	new = lone_lisp_bytes_of(lone, &value);
	lone_memory_move(bytes.pointer, new.pointer, new.count);

	return value;
}
