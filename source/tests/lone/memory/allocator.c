/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/memory/allocator.h>
#include <lone/system.h>
#include <lone/test.h>

static LONE_TEST_FUNCTION(test_usable_size_overflow)
{
	struct lone_system *system;

	system = test->context;

	lone_test_assert_long_equal(suite, test, lone_memory_usable_size(system, SIZE_MAX, 2, 1), 0);
	lone_test_assert_long_equal(suite, test, lone_memory_usable_size(system, SIZE_MAX, 1, 1), 0);
}

long lone(int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	struct lone_system system;

	struct lone_test_case cases[] = {

		LONE_TEST_CASE_WITH_CONTEXT("lone/memory/allocator/usable-size-overflow", test_usable_size_overflow, &system),

		LONE_TEST_CASE_NULL(),
	};

	struct lone_test_suite suite = LONE_TEST_SUITE(cases);

	lone_system_initialize(&system, auxv);

	switch (lone_test_suite_run(&suite)) {
	case LONE_TEST_RESULT_PASS: return 0;
	case LONE_TEST_RESULT_FAIL: return 1;
	case LONE_TEST_RESULT_SKIP: return 2;
	default: __builtin_trap();
	}
}

#include <lone/architecture/linux/entry.c>
