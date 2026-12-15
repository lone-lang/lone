/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp.h>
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

static LONE_TEST_FUNCTION(test_grow_trailing_nul)
{
	enum lone_lisp_bytes_grow_result result;
	struct lone_lisp_value bytes;
	struct lone_bytes content;
	struct lone_lisp *lone;
	size_t allocation;

	lone = test->context;
	bytes = lone_lisp_bytes_create(lone, 1);
	allocation = lone_lisp_heap_value_of(lone, bytes)->as.bytes.allocation;

	/* trailing NUL needs one more byte */
	result = lone_lisp_bytes_grow(lone, bytes, allocation - 1);
	lone_test_assert_long_equal(suite, test, result, LONE_LISP_BYTES_GROW_SUCCESSFUL);
	lone_test_assert_true(suite, test, lone_lisp_heap_value_of(lone, bytes)->as.bytes.allocation > allocation);

	content = lone_lisp_bytes_of(lone, &bytes);
	lone_test_assert_long_equal(suite, test, content.count, 1);
	lone_test_assert_long_equal(suite, test, content.pointer[1], 0);
}

long lone(int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	struct lone_system system;
	struct lone_lisp interpreter;

	struct lone_test_case cases[] = {

		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/bytes/grow-overflow", test_grow_overflow, &interpreter),
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/bytes/grow-trailing-nul", test_grow_trailing_nul, &interpreter),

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
