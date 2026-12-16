/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/linux.h>
#include <lone/memory/functions.h>

static struct lone_lisp_value lone_lisp_bytes_from_c_string(struct lone_lisp *lone, char *string)
{
	return lone_lisp_bytes_transfer(lone, (unsigned char *) string, lone_c_string_length(string), false);
}

static struct lone_lisp_value lone_lisp_auxiliary_word_to_bytes(struct lone_lisp *lone,
		struct lone_auxiliary_vector *auxiliary)
{
	unsigned long *word = &auxiliary->value.as.unsigned_integer;

	/* the word itself lives on the initial process stack */
	return lone_lisp_bytes_transfer(lone, (unsigned char *) word, sizeof(*word), false);
}

static void lone_lisp_auxiliary_value_to_table(struct lone_lisp *lone,
		struct lone_lisp_value table, struct lone_lisp_value unknowns,
		struct lone_auxiliary_vector *auxiliary)
{
	struct lone_lisp_value key, value;

	switch (auxiliary->type) {

	case AT_IGNORE:
		return;

#ifdef AT_BASE_PLATFORM
	case AT_BASE_PLATFORM:
		key = lone_lisp_intern_c_string(lone, "base-platform");
		value = lone_lisp_bytes_from_c_string(lone, auxiliary->value.as.c_string);
		break;
#endif

#ifdef AT_PLATFORM
	case AT_PLATFORM:
		key = lone_lisp_intern_c_string(lone, "platform");
		value = lone_lisp_bytes_from_c_string(lone, auxiliary->value.as.c_string);
		break;
#endif

#ifdef AT_HWCAP
	case AT_HWCAP:
		key = lone_lisp_intern_c_string(lone, "hardware-capabilities");
		value = lone_lisp_auxiliary_word_to_bytes(lone, auxiliary);
		break;
#endif

#ifdef AT_HWCAP2
	case AT_HWCAP2:
		key = lone_lisp_intern_c_string(lone, "hardware-capabilities-2");
		value = lone_lisp_auxiliary_word_to_bytes(lone, auxiliary);
		break;
#endif

#ifdef AT_HWCAP3
	case AT_HWCAP3:
		key = lone_lisp_intern_c_string(lone, "hardware-capabilities-3");
		value = lone_lisp_auxiliary_word_to_bytes(lone, auxiliary);
		break;
#endif

#ifdef AT_HWCAP4
	case AT_HWCAP4:
		key = lone_lisp_intern_c_string(lone, "hardware-capabilities-4");
		value = lone_lisp_auxiliary_word_to_bytes(lone, auxiliary);
		break;
#endif

#ifdef AT_FLAGS
	case AT_FLAGS:
		key = lone_lisp_intern_c_string(lone, "flags");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_NOTELF
	case AT_NOTELF:
		key = lone_lisp_intern_c_string(lone, "not-ELF");
		value = lone_lisp_boolean_for(auxiliary->value.as.unsigned_integer != 0);
		break;
#endif

#ifdef AT_BASE
	case AT_BASE:
		key = lone_lisp_intern_c_string(lone, "interpreter-base-address");
		value = lone_lisp_integer_from_pointer(auxiliary->value.as.pointer);
		break;
#endif

#ifdef AT_ENTRY
	case AT_ENTRY:
		key = lone_lisp_intern_c_string(lone, "entry-point");
		value = lone_lisp_integer_from_pointer(auxiliary->value.as.pointer);
		break;
#endif

#ifdef AT_SYSINFO_EHDR
	case AT_SYSINFO_EHDR:
		key = lone_lisp_intern_c_string(lone, "vDSO");
		value = lone_lisp_integer_from_pointer(auxiliary->value.as.pointer);
		break;
#endif

#ifdef AT_PHDR
	case AT_PHDR:
		key = lone_lisp_intern_c_string(lone, "program-header-table-address");
		value = lone_lisp_integer_from_pointer(auxiliary->value.as.pointer);
		break;
#endif

#ifdef AT_PHENT
	case AT_PHENT:
		key = lone_lisp_intern_c_string(lone, "program-header-table-entry-size");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_PHNUM
	case AT_PHNUM:
		key = lone_lisp_intern_c_string(lone, "program-header-table-entry-count");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_EXECFN
	case AT_EXECFN:
		key = lone_lisp_intern_c_string(lone, "executable-file-name");
		value = lone_lisp_bytes_from_c_string(lone, auxiliary->value.as.c_string);
		break;
#endif

#ifdef AT_EXECFD
	case AT_EXECFD:
		key = lone_lisp_intern_c_string(lone, "executable-file-descriptor");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_UID
	case AT_UID:
		key = lone_lisp_intern_c_string(lone, "user-id");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_EUID
	case AT_EUID:
		key = lone_lisp_intern_c_string(lone, "effective-user-id");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_GID
	case AT_GID:
		key = lone_lisp_intern_c_string(lone, "group-id");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_EGID
	case AT_EGID:
		key = lone_lisp_intern_c_string(lone, "effective-group-id");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_PAGESZ
	case AT_PAGESZ:
		key = lone_lisp_intern_c_string(lone, "page-size");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_CLKTCK
	case AT_CLKTCK:
		key = lone_lisp_intern_c_string(lone, "clock-tick");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_RANDOM
	case AT_RANDOM:
		key = lone_lisp_intern_c_string(lone, "random");
		value = lone_lisp_bytes_transfer(lone, auxiliary->value.as.bytes, 16, false);
		break;
#endif

#ifdef AT_SECURE
	case AT_SECURE:
		key = lone_lisp_intern_c_string(lone, "secure");
		value = lone_lisp_boolean_for(auxiliary->value.as.unsigned_integer != 0);
		break;
#endif

#ifdef AT_MINSIGSTKSZ
	case AT_MINSIGSTKSZ:
		key = lone_lisp_intern_c_string(lone, "minimum-signal-delivery-stack-size");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_RSEQ_FEATURE_SIZE
	case AT_RSEQ_FEATURE_SIZE:
		key = lone_lisp_intern_c_string(lone, "restartable-sequences-supported-feature-size");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

#ifdef AT_RSEQ_ALIGN
	case AT_RSEQ_ALIGN:
		key = lone_lisp_intern_c_string(lone, "restartable-sequences-allocation-alignment");
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		break;
#endif

	default:
		key = lone_lisp_integer_create((lone_lisp_integer) auxiliary->type);
		value = lone_lisp_integer_create(auxiliary->value.as.signed_integer);
		lone_lisp_table_set(lone, unknowns, key, value);
		return;
	}

	lone_lisp_table_set(lone, table, key, value);
}

static struct lone_lisp_value lone_lisp_auxiliary_vector_to_table(struct lone_lisp *lone, struct lone_auxiliary_vector *auxiliary_vector)
{
	struct lone_lisp_value table, unknowns;
	size_t i;

	table = lone_lisp_table_create(lone, 32, lone_lisp_nil());
	unknowns = lone_lisp_table_create(lone, 2, lone_lisp_nil());

	for (i = 0; auxiliary_vector[i].type != AT_NULL; ++i) {
		lone_lisp_auxiliary_value_to_table(lone, table, unknowns, &auxiliary_vector[i]);
	}

	if (lone_lisp_table_count(lone, unknowns)) {
		lone_lisp_table_set(lone, table, lone_lisp_intern_c_string(lone, "unknown"), unknowns);
	}

	return table;
}

static struct lone_lisp_value lone_lisp_environment_to_table(struct lone_lisp *lone, char **envp)
{
	struct lone_lisp_value table, key, value;
	char *name, *separator;

	table = lone_lisp_table_create(lone, 64, lone_lisp_nil());

	for (; *envp; ++envp) {
		name = *envp;
		separator = name;
		while (*separator && *separator != '=') { ++separator; }

		/* table keys must be frozen, so they cannot borrow foreign memory */
		key = lone_lisp_bytes_copy(lone, (unsigned char *) name, (size_t) (separator - name));
		if (!lone_lisp_is_inline_bytes(key)) { lone_lisp_heap_value_of(lone, key)->frozen = true; }

		value = *separator == '='? lone_lisp_bytes_from_c_string(lone, separator + 1) : lone_lisp_nil();
		lone_lisp_table_set(lone, table, key, value);
	}

	return table;
}

static struct lone_lisp_value lone_lisp_arguments_to_vector(struct lone_lisp *lone, int argc, char **argv)
{
	struct lone_lisp_value arguments;
	int i;

	arguments = lone_lisp_vector_create(lone, (size_t) argc);

	for (i = 0; i < argc; ++i) {
		lone_lisp_vector_push(lone, arguments, lone_lisp_bytes_from_c_string(lone, argv[i]));
	}

	return arguments;
}

void lone_lisp_linux_process_parameters_initialize(struct lone_lisp *lone,
		struct lone_lisp_linux_process_parameters *parameters,
		int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	parameters->argument_count   = lone_lisp_integer_create(argc);
	parameters->arguments        = lone_lisp_arguments_to_vector(lone, argc, argv);
	parameters->environment      = lone_lisp_environment_to_table(lone, envp);
	parameters->auxiliary_vector = lone_lisp_auxiliary_vector_to_table(lone, auxv);
}
