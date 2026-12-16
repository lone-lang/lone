/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp.h>
#include <lone/lisp/linux.h>
#include <lone/system.h>
#include <lone/test.h>

static LONE_TEST_FUNCTION(test_environment_entries)
{
	struct lone_lisp *lone = test->context;
	struct lone_lisp_linux_process_parameters parameters;
	struct lone_auxiliary_vector auxv[] = { { .type = AT_NULL } };
	struct lone_lisp_optional_value entry;
	struct lone_lisp_value key;
	struct lone_bytes value;
	char *envp[] = {
		"NAME", "EMPTY=", "=unnamed", "DUP=first", "DUP=last=value", "\xff\n=\x01\n\xfe", 0
	};
	size_t i;

	struct {
		struct lone_bytes name;
		char *value;
	} cases[] = {
		{ LONE_BYTES_INIT_FROM_LITERAL("NAME"),   0 },
		{ LONE_BYTES_INIT_FROM_LITERAL("EMPTY"),  "" },
		{ LONE_BYTES_INIT_FROM_LITERAL(""),       "unnamed" },
		{ LONE_BYTES_INIT_FROM_LITERAL("DUP"),    "last=value" },
		{ LONE_BYTES_INIT_FROM_LITERAL("\xff\n"), "\x01\n\xfe" },
	};
	size_t count = sizeof(cases) / sizeof(cases[0]);

	lone_lisp_linux_process_parameters_initialize(lone, &parameters, 0, 0, envp, auxv);
	lone_test_assert_unsigned_long_equal(suite, test, count, lone_lisp_table_count(lone, parameters.environment));

	for (i = 0; i < count; ++i) {
		key = lone_lisp_inline_bytes_create(cases[i].name.pointer, cases[i].name.count);
		entry = lone_lisp_table_get_own(lone, parameters.environment, key);
		if (!lone_test_assert_true(suite, test, entry.present)) { continue; }

		if (!cases[i].value) {
			lone_test_assert_true(suite, test, lone_lisp_is_nil(entry.value));
		} else if (lone_test_assert_true(suite, test, lone_lisp_is_bytes(lone, entry.value))) {
			value = lone_lisp_bytes_of(lone, &entry.value);
			lone_test_assert_true(suite, test, lone_bytes_is_equal_to_c_string(value, cases[i].value));
		}
	}
}

static LONE_TEST_FUNCTION(test_hardware_capabilities)
{
	struct lone_lisp *lone = test->context;
	struct lone_lisp_linux_process_parameters parameters;
	struct lone_lisp_value key, value;
	struct lone_bytes expected;
	char *envp[] = { 0 };
	size_t i;

	struct {
		unsigned long type;
		char *name;
		unsigned long mask;
	} cases[] = {
		{ AT_HWCAP,  "hardware-capabilities",   0 },
#ifdef AT_HWCAP2
		{ AT_HWCAP2, "hardware-capabilities-2", 0x8000000000000001UL },
#endif
#ifdef AT_HWCAP3
		{ AT_HWCAP3, "hardware-capabilities-3", 0x0080000000000000UL },
#endif
#ifdef AT_HWCAP4
		{ AT_HWCAP4, "hardware-capabilities-4", 0x0123456789ABCDEFUL },
#endif
		{ AT_NULL, 0, 0 }
	};

	struct lone_auxiliary_vector auxv[sizeof(cases) / sizeof(cases[0]) + 1] = { { .type = AT_IGNORE } };

	for (i = 0; cases[i].type != AT_NULL; ++i) {
		auxv[i + 1].type = cases[i].type;
		auxv[i + 1].value.as.unsigned_integer = cases[i].mask;
	}

	lone_lisp_linux_process_parameters_initialize(lone, &parameters, 0, 0, envp, auxv);
	lone_test_assert_unsigned_long_equal(suite, test,
			i, lone_lisp_table_count(lone, parameters.auxiliary_vector));

	for (i = 0; cases[i].type != AT_NULL; ++i) {
		key = lone_lisp_intern_c_string(lone, cases[i].name);
		value = lone_lisp_table_get(lone, parameters.auxiliary_vector, key);
		if (!lone_test_assert_true(suite, test, lone_lisp_is_bytes(lone, value))) { continue; }

		expected = LONE_BYTES_VALUE(sizeof(cases[i].mask), &cases[i].mask);
		lone_test_assert_true(suite, test, lone_bytes_is_equal(expected, lone_lisp_bytes_of(lone, &value)));
	}
}

static LONE_TEST_FUNCTION(test_platform_names)
{
	struct lone_lisp *lone = test->context;
	struct lone_lisp_linux_process_parameters parameters;
	struct lone_lisp_value key, value;
	struct lone_auxiliary_vector auxv[] = {
		/* "テスト" in Shift-JIS fits exactly in inline bytes. */
		{ .type = AT_PLATFORM,      .value.as.c_string = "\x83\x65\x83\x58\x83\x67" },
		{ .type = AT_BASE_PLATFORM, .value.as.c_string = "base-cpu-\xfe" },
		{ .type = AT_NULL }
	};
	char *names[] = { "platform", "base-platform" };
	char *envp[] = { 0 };
	size_t i;

	lone_lisp_linux_process_parameters_initialize(lone, &parameters, 0, 0, envp, auxv);
	for (i = 0; auxv[i].type != AT_NULL; ++i) {
		key = lone_lisp_intern_c_string(lone, names[i]);
		value = lone_lisp_table_get(lone, parameters.auxiliary_vector, key);
		if (!lone_test_assert_true(suite, test, lone_lisp_is_bytes(lone, value))) { continue; }

		lone_test_assert_true(suite, test,
				lone_bytes_is_equal_to_c_string(lone_lisp_bytes_of(lone, &value), auxv[i].value.as.c_string));
	}
}

static LONE_TEST_FUNCTION(test_auxiliary_integers)
{
	struct lone_lisp *lone = test->context;
	struct lone_lisp_linux_process_parameters parameters;
	struct lone_lisp_value key, value;
	char *envp[] = { 0 };
	size_t i;

	struct {
		unsigned long type;
		char *name;
		long value;
	} cases[] = {
		{ AT_EXECFD, "executable-file-descriptor", 7 },
		{ AT_PHDR,   "program-header-table-address", 0x400040 },
		{ AT_PHENT,  "program-header-table-entry-size", 56 },
		{ AT_PHNUM,  "program-header-table-entry-count", 9 },
		{ AT_PAGESZ, "page-size", 4096 },
		{ AT_BASE,   "interpreter-base-address", 0x7fff12340000 },
		{ AT_FLAGS,  "flags", 1 },
		{ AT_ENTRY,  "entry-point", 0x401000 },
		{ AT_UID,    "user-id", 1000 },
		{ AT_EUID,   "effective-user-id", 1001 },
		{ AT_GID,    "group-id", 1002 },
		{ AT_EGID,   "effective-group-id", 1003 },
		{ AT_CLKTCK, "clock-tick", 100 },
#ifdef AT_SYSINFO_EHDR
		{ AT_SYSINFO_EHDR, "vDSO", 0x7fff56780000 },
#endif
#ifdef AT_MINSIGSTKSZ
		{ AT_MINSIGSTKSZ, "minimum-signal-delivery-stack-size", 8192 },
#endif
#ifdef AT_RSEQ_FEATURE_SIZE
		{ AT_RSEQ_FEATURE_SIZE, "restartable-sequences-supported-feature-size", 28 },
#endif
#ifdef AT_RSEQ_ALIGN
		{ AT_RSEQ_ALIGN, "restartable-sequences-allocation-alignment", 32 },
#endif
		{ AT_NULL, 0, 0 }
	};

	struct lone_auxiliary_vector auxv[sizeof(cases) / sizeof(cases[0])];

	for (i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
		auxv[i].type = cases[i].type;
		auxv[i].value.as.signed_integer = cases[i].value;
	}

	lone_lisp_linux_process_parameters_initialize(lone, &parameters, 0, 0, envp, auxv);
	for (i = 0; cases[i].type != AT_NULL; ++i) {
		key = lone_lisp_intern_c_string(lone, cases[i].name);
		value = lone_lisp_table_get(lone, parameters.auxiliary_vector, key);
		if (!lone_test_assert_true(suite, test, lone_lisp_is_integer(lone, value))) { continue; }
		lone_test_assert_long_equal(suite, test, cases[i].value, lone_lisp_integer_of(value));
	}
}

static LONE_TEST_FUNCTION(test_unknown_auxiliary_entries)
{
	struct lone_lisp *lone = test->context;
	struct lone_lisp_linux_process_parameters parameters;
	struct lone_lisp_value key, unknowns, value;
	struct lone_auxiliary_vector auxv[] = {
		{ .type = 0xffff, .value.as.signed_integer = 42 },
		{ .type = AT_IGNORE },
		{ .type = AT_NULL },
		{ .type = 0xfffe, .value.as.signed_integer = 43 },
		{ .type = AT_NULL }
	};
	char *envp[] = { 0 };

	lone_lisp_linux_process_parameters_initialize(lone, &parameters, 0, 0, envp, auxv);
	key = lone_lisp_intern_c_string(lone, "unknown");
	unknowns = lone_lisp_table_get(lone, parameters.auxiliary_vector, key);
	if (!lone_test_assert_true(suite, test, lone_lisp_is_table(lone, unknowns))) { return; }

	lone_test_assert_unsigned_long_equal(suite, test, 1, lone_lisp_table_count(lone, unknowns));
	value = lone_lisp_table_get(lone, unknowns, lone_lisp_integer_create(0xffff));
	lone_test_assert_true(suite, test, lone_lisp_is_identical(lone, value, lone_lisp_integer_create(42)));
}

static LONE_TEST_FUNCTION(test_auxiliary_flags)
{
	struct lone_lisp *lone = test->context;
	struct lone_lisp_linux_process_parameters parameters;
	struct lone_lisp_value secure, not_elf, table;
	struct lone_auxiliary_vector auxv[] = {
		{ .type = AT_SECURE },
		{ .type = AT_NOTELF },
		{ .type = AT_NULL }
	};
	char *envp[] = { 0 };

	secure = lone_lisp_intern_c_string(lone, "secure");
	not_elf = lone_lisp_intern_c_string(lone, "not-ELF");

	auxv[1].value.as.unsigned_integer = 2;
	lone_lisp_linux_process_parameters_initialize(lone, &parameters, 0, 0, envp, auxv);
	table = parameters.auxiliary_vector;
	lone_test_assert_true(suite, test, lone_lisp_is_false(lone_lisp_table_get(lone, table, secure)));
	lone_test_assert_true(suite, test, lone_lisp_is_true(lone_lisp_table_get(lone, table, not_elf)));

	auxv[0].value.as.unsigned_integer = 1;
	auxv[1].value.as.unsigned_integer = 0;
	lone_lisp_linux_process_parameters_initialize(lone, &parameters, 0, 0, envp, auxv);
	table = parameters.auxiliary_vector;
	lone_test_assert_true(suite, test, lone_lisp_is_true(lone_lisp_table_get(lone, table, secure)));
	lone_test_assert_true(suite, test, lone_lisp_is_false(lone_lisp_table_get(lone, table, not_elf)));
}

long lone(int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	struct lone_system system;
	struct lone_lisp interpreter;
	struct lone_test_case cases[] = {
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/linux/environment-entries", test_environment_entries, &interpreter),
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/linux/hardware-capabilities", test_hardware_capabilities, &interpreter),
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/linux/platform-names", test_platform_names, &interpreter),
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/linux/auxiliary-integers", test_auxiliary_integers, &interpreter),
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/linux/unknown-auxiliary-entries", test_unknown_auxiliary_entries, &interpreter),
		LONE_TEST_CASE_WITH_CONTEXT("lone/lisp/linux/auxiliary-flags", test_auxiliary_flags, &interpreter),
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
