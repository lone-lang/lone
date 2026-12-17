/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp.h>
#include <lone/lisp/module/path.h>
#include <lone/linux.h>
#include <lone/system.h>
#include <lone/test.h>

static LONE_TEST_FUNCTION(test_open_and_append)
{
	struct lone_lisp *lone = test->context;
	struct lone_lisp_value environment, key, variable, entry, dot, directory;
	struct stat status;
	int fd;

	environment = lone_lisp_table_create(lone, 4, lone_lisp_nil());
	key = lone_lisp_bytes_copy(lone, (unsigned char *) "ROOT", 4);
	variable = lone_lisp_intern_c_string(lone, "ROOT");
	dot = lone_lisp_bytes_copy(lone, (unsigned char *) ".", 1);
	entry = lone_lisp_list_build(lone, 2, &variable, &dot);
	lone_lisp_table_set(lone, environment, key, dot);

	fd = lone_lisp_module_path_open(lone, entry, environment);
	lone_test_assert_true(suite, test, fd >= 0);
	if (fd < 0) { return; }
	lone_test_assert_true(suite, test, linux_fstat(fd, &status) == 0 && S_ISDIR(status.st_mode));
	lone_test_assert_u64_equal(suite, test, 0, lone_lisp_vector_count(lone, lone->modules.path));

	/* opening the same entry must consult the environment again */
	lone_lisp_table_delete(lone, environment, key);
	lone_test_assert_int_equal(suite, test, -ENOENT, lone_lisp_module_path_open(lone, entry, environment));

	entry = lone_lisp_list_create(lone, dot, variable);
	lone_test_assert_int_equal(suite, test, -EINVAL, lone_lisp_module_path_open(lone, entry, environment));

	lone_lisp_module_path_append(lone, fd);
	lone_test_assert_u64_equal(suite, test, 1, lone_lisp_vector_count(lone, lone->modules.path));
	directory = lone_lisp_vector_get_value_at(lone, lone->modules.path, 0);
	lone_test_assert_true(suite, test, lone_lisp_is_identical(lone, directory, lone_lisp_integer_create(fd)));
}

long lone(int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	struct lone_system system;
	struct lone_lisp interpreter;
	struct lone_test_case cases[] = {
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/module/path/open-and-append", test_open_and_append, &interpreter),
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
