/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp.h>
#include <lone/lisp/hash.h>
#include <lone/system.h>
#include <lone/test.h>

static LONE_TEST_FUNCTION(test_hash_lookup)
{
	struct lone_lisp *lone = test->context;
	struct lone_lisp_value table, symbol, text, buffer;
	struct lone_bytes bytes;
	unsigned char data[LONE_LISP_INLINE_MAX_LENGTH + 1];
	size_t i;

	for (i = 0; i < sizeof(data); ++i) { data[i] = 'a' + i; }
	table = lone_lisp_table_create(lone, 4, lone_lisp_nil());

	for (i = 0; i <= sizeof(data); ++i) {
		bytes = LONE_BYTES_VALUE(i, data);
		symbol = lone_lisp_intern_bytes(lone, bytes, true);
		text = lone_lisp_text_copy(lone, data, i);
		buffer = lone_lisp_bytes_copy(lone, data, i);
		if (!lone_lisp_is_inline_bytes(buffer)) { lone_lisp_heap_value_of(lone, buffer)->frozen = true; }

		/* Lookup by raw bytes must use the same hash as inserting the key. */
		lone_test_assert_u64_equal(suite, test,
				lone_lisp_hash_as_symbol(lone, bytes), lone_lisp_hash_of(lone, symbol));
		lone_test_assert_u64_equal(suite, test,
				lone_lisp_hash_as_text(lone, bytes), lone_lisp_hash_of(lone, text));
		lone_test_assert_u64_equal(suite, test,
				lone_lisp_hash_as_bytes(lone, bytes), lone_lisp_hash_of(lone, buffer));

		/* The same bytes name three distinct keys. */
		lone_lisp_table_set(lone, table, symbol, symbol);
		lone_lisp_table_set(lone, table, text, text);
		lone_lisp_table_set(lone, table, buffer, buffer);

		lone_test_assert_true(suite, test,
				lone_lisp_is_identical(lone, symbol, lone_lisp_table_get_by_symbol(lone, table, bytes)));
		lone_test_assert_true(suite, test,
				lone_lisp_is_identical(lone, text, lone_lisp_table_get_by_text(lone, table, bytes)));
		lone_test_assert_true(suite, test,
				lone_lisp_is_identical(lone, buffer, lone_lisp_table_get_by_bytes(lone, table, bytes)));
	}
}

long lone(int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	struct lone_system system;
	struct lone_lisp interpreter;
	struct lone_test_case cases[] = {
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/hash/lookup", test_hash_lookup, &interpreter),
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
