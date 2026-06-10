/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp.h>
#include <lone/lisp/machine.h>
#include <lone/lisp/machine/stack.h>
#include <lone/lisp/modules/intrinsic/bytes.h>
#include <lone/system.h>
#include <lone/test.h>

static LONE_TEST_FUNCTION(test_grow_overflow)
{
	enum lone_lisp_bytes_grow_result result;
	struct lone_lisp_value bytes;
	struct lone_bytes before;
	struct lone_bytes after;
	struct lone_lisp *lone;
	size_t allocation;

	lone = test->context;
	bytes = lone_lisp_bytes_create(lone, 1);
	before = lone_lisp_bytes_of(lone, &bytes);
	allocation = lone_lisp_heap_value_of(lone, bytes)->as.bytes.allocation;

	before.pointer[0] = 42;

	/* trailing NUL fits but rounding to a whole page would overflow */
	result = lone_lisp_bytes_grow(lone, bytes, SIZE_MAX - 2);
	lone_test_assert_long_equal(suite, test, result, LONE_LISP_BYTES_GROW_OVERFLOW);

	after = lone_lisp_bytes_of(lone, &bytes);
	lone_test_assert_true(suite, test, before.pointer == after.pointer);
	lone_test_assert_long_equal(suite, test, lone_lisp_heap_value_of(lone, bytes)->as.bytes.allocation, allocation);
	lone_test_assert_long_equal(suite, test, after.count, 1);
	lone_test_assert_long_equal(suite, test, after.pointer[0], 42);
	lone_test_assert_long_equal(suite, test, after.pointer[1], 0);
}

static LONE_TEST_FUNCTION(test_reserve_capacity)
{
	struct lone_lisp_value bytes, capacity, arguments;
	struct lone_lisp_machine machine;
	struct lone_bytes content;
	struct lone_lisp *lone;
	size_t allocation;
	long step;

	lone = test->context;
	bytes = lone_lisp_bytes_create(lone, 1);
	allocation = lone_lisp_heap_value_of(lone, bytes)->as.bytes.allocation;
	lone_lisp_bytes_of(lone, &bytes).pointer[0] = 42;

	lone_lisp_machine_initialize(&machine, lone_lisp_machine_allocate_stack(lone, 1), 1);

	/* the requested capacity includes the byte already in use */
	capacity = lone_lisp_integer_create((lone_lisp_integer) allocation - 1);
	arguments = lone_lisp_list_build(lone, 2, &bytes, &capacity);
	lone_lisp_machine_push_value(lone, &machine, arguments);
	step = lone_lisp_primitive_bytes_reserve(lone, &machine, 0);
	lone_test_assert_long_equal(suite, test, step, 0);
	lone_test_assert_long_equal(suite, test, lone_lisp_heap_value_of(lone, bytes)->as.bytes.allocation, allocation);
	lone_lisp_machine_pop_value(lone, &machine);

	/* one more byte requires a larger allocation to fit the trailing NUL */
	capacity = lone_lisp_integer_create((lone_lisp_integer) allocation);
	arguments = lone_lisp_list_build(lone, 2, &bytes, &capacity);
	lone_lisp_machine_push_value(lone, &machine, arguments);
	step = lone_lisp_primitive_bytes_reserve(lone, &machine, 0);
	lone_test_assert_long_equal(suite, test, step, 0);
	lone_test_assert_true(suite, test, lone_lisp_heap_value_of(lone, bytes)->as.bytes.allocation > allocation);

	content = lone_lisp_bytes_of(lone, &bytes);
	lone_test_assert_long_equal(suite, test, content.count, 1);
	lone_test_assert_long_equal(suite, test, content.pointer[0], 42);
	lone_test_assert_long_equal(suite, test, content.pointer[1], 0);

	lone_lisp_machine_deallocate_stack(lone, machine.stack);
}

long lone(int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	struct lone_system system;
	struct lone_lisp interpreter;

	struct lone_test_case cases[] = {

		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/bytes/grow-overflow", test_grow_overflow, &interpreter),
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/bytes/reserve-capacity", test_reserve_capacity, &interpreter),

		LONE_TEST_CASE_NULL(),
	};

	struct lone_test_suite suite = LONE_TEST_SUITE(cases);

	lone_system_initialize(&system, auxv);
	lone_lisp_initialize(&interpreter, &system, __builtin_frame_address(0));

	switch (lone_test_suite_run(&suite)) {
	case LONE_TEST_RESULT_PASS: return 0;
	case LONE_TEST_RESULT_FAIL: return 1;
	case LONE_TEST_RESULT_SKIP: return 2;
	default: __builtin_trap();
	}
}

#include <lone/architecture/linux/entry.c>
