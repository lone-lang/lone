/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/types.h>
#include <lone/lisp/definitions.h>
#include <lone/test.h>
#include <lone/linux.h>

#define ASSERT_INLINE_SYMBOL(suite, test, macro_tagged, bytes, length)            \
	lone_test_assert_long_equal(                                              \
		suite,                                                            \
		test,                                                             \
		macro_tagged,                                                     \
		lone_lisp_inline_symbol_create(                                   \
			(unsigned char *) bytes,                                  \
			length).tagged                                            \
	)

static LONE_TEST_FUNCTION(test_u8)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_2('u', '8'),
		"u8",
		2
	);
}

static LONE_TEST_FUNCTION(test_s8)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_2('s', '8'),
		"s8",
		2
	);
}

static LONE_TEST_FUNCTION(test_u16)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_3('u', '1', '6'),
		"u16",
		3
	);
}

static LONE_TEST_FUNCTION(test_s16)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_3('s', '1', '6'),
		"s16",
		3
	);
}

static LONE_TEST_FUNCTION(test_u32)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_3('u', '3', '2'),
		"u32",
		3
	);
}

static LONE_TEST_FUNCTION(test_s32)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_3('s', '3', '2'),
		"s32",
		3
	);
}

static LONE_TEST_FUNCTION(test_u64)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_3('u', '6', '4'),
		"u64",
		3
	);
}

static LONE_TEST_FUNCTION(test_s64)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_3('s', '6', '4'),
		"s64",
		3
	);
}

static LONE_TEST_FUNCTION(test_u16le)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '1', '6', 'l', 'e'),
		"u16le",
		5
	);
}

static LONE_TEST_FUNCTION(test_s16le)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '1', '6', 'l', 'e'),
		"s16le",
		5
	);
}

static LONE_TEST_FUNCTION(test_u32le)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '3', '2', 'l', 'e'),
		"u32le",
		5
	);
}

static LONE_TEST_FUNCTION(test_s32le)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '3', '2', 'l', 'e'),
		"s32le",
		5
	);
}

static LONE_TEST_FUNCTION(test_u64le)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '6', '4', 'l', 'e'),
		"u64le",
		5
	);
}

static LONE_TEST_FUNCTION(test_s64le)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '6', '4', 'l', 'e'),
		"s64le",
		5
	);
}

static LONE_TEST_FUNCTION(test_u16be)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '1', '6', 'b', 'e'),
		"u16be",
		5
	);
}

static LONE_TEST_FUNCTION(test_s16be)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '1', '6', 'b', 'e'),
		"s16be",
		5
	);
}

static LONE_TEST_FUNCTION(test_u32be)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '3', '2', 'b', 'e'),
		"u32be",
		5
	);
}

static LONE_TEST_FUNCTION(test_s32be)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '3', '2', 'b', 'e'),
		"s32be",
		5
	);
}

static LONE_TEST_FUNCTION(test_u64be)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('u', '6', '4', 'b', 'e'),
		"u64be",
		5
	);
}

static LONE_TEST_FUNCTION(test_s64be)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_5('s', '6', '4', 'b', 'e'),
		"s64be",
		5
	);
}

static LONE_TEST_FUNCTION(test_length_1_boundary)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_1('x'),
		"x",
		1
	);
}

static LONE_TEST_FUNCTION(test_length_6_boundary)
{
	ASSERT_INLINE_SYMBOL(
		suite,
		test,
		LONE_LISP_INLINE_SYMBOL_TAGGED_6('a', 'b', 'c', 'd', 'e', 'f'),
		"abcdef",
		6
	);
}

void lone(struct lone_system *system, struct lone_auxiliary_vector *auxiliary)
{
	struct lone_test_case cases[] = {

		LONE_TEST_CASE("lone/lisp/inline-constants/u8",    test_u8),
		LONE_TEST_CASE("lone/lisp/inline-constants/s8",    test_s8),
		LONE_TEST_CASE("lone/lisp/inline-constants/u16",   test_u16),
		LONE_TEST_CASE("lone/lisp/inline-constants/s16",   test_s16),
		LONE_TEST_CASE("lone/lisp/inline-constants/u32",   test_u32),
		LONE_TEST_CASE("lone/lisp/inline-constants/s32",   test_s32),
		LONE_TEST_CASE("lone/lisp/inline-constants/u64",   test_u64),
		LONE_TEST_CASE("lone/lisp/inline-constants/s64",   test_s64),
		LONE_TEST_CASE("lone/lisp/inline-constants/u16le", test_u16le),
		LONE_TEST_CASE("lone/lisp/inline-constants/s16le", test_s16le),
		LONE_TEST_CASE("lone/lisp/inline-constants/u32le", test_u32le),
		LONE_TEST_CASE("lone/lisp/inline-constants/s32le", test_s32le),
		LONE_TEST_CASE("lone/lisp/inline-constants/u64le", test_u64le),
		LONE_TEST_CASE("lone/lisp/inline-constants/s64le", test_s64le),
		LONE_TEST_CASE("lone/lisp/inline-constants/u16be", test_u16be),
		LONE_TEST_CASE("lone/lisp/inline-constants/s16be", test_s16be),
		LONE_TEST_CASE("lone/lisp/inline-constants/u32be", test_u32be),
		LONE_TEST_CASE("lone/lisp/inline-constants/s32be", test_s32be),
		LONE_TEST_CASE("lone/lisp/inline-constants/u64be", test_u64be),
		LONE_TEST_CASE("lone/lisp/inline-constants/s64be", test_s64be),

		LONE_TEST_CASE("lone/lisp/inline-constants/length-1", test_length_1_boundary),
		LONE_TEST_CASE("lone/lisp/inline-constants/length-6", test_length_6_boundary),

		LONE_TEST_CASE_NULL(),

	};

	struct lone_test_suite suite = LONE_TEST_SUITE(cases);
	enum lone_test_result result;

	result = lone_test_suite_run(&suite);

	switch (result) {
	case LONE_TEST_RESULT_PASS:
		linux_exit(0);
	case LONE_TEST_RESULT_FAIL:
		linux_exit(1);
	case LONE_TEST_RESULT_SKIP:
		linux_exit(2);
	default:
		linux_exit(-1);
	}
}

#include <lone/architecture/linux/entry.c>
