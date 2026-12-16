/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/modules/intrinsic/linux.h>
#include <lone/lisp/modules/intrinsic/lone.h>

#include <lone/lisp/machine.h>
#include <lone/lisp/machine/stack.h>
#include <lone/lisp/module.h>

#include <lone/linux.h>

static void lone_lisp_fill_linux_system_call_table(struct lone_lisp *lone, struct lone_lisp_value linux_system_call_table)
{
	size_t i;

	static struct linux_system_call {
		char *symbol;
		lone_lisp_integer number;
	} linux_system_calls[] = {

		/* huge generated array initializer with all the system calls found on the host platform */
		#include <lone/lisp/modules/intrinsic/linux/NR.c>

	};

	for (i = 0; i < (sizeof(linux_system_calls)/sizeof(linux_system_calls[0])); ++i) {
		lone_lisp_table_set(lone, linux_system_call_table,
				lone_lisp_intern_c_string(lone, linux_system_calls[i].symbol),
				lone_lisp_integer_create(linux_system_calls[i].number));
	}
}

void lone_lisp_modules_intrinsic_linux_initialize(struct lone_lisp *lone,
		const struct lone_lisp_linux_process_parameters *parameters)
{
	struct lone_lisp_value name, module, linux_system_call_table;
	struct lone_lisp_function_flags flags;

	name = lone_lisp_intern_c_string(lone, "linux");
	module = lone_lisp_module_for_name(lone, name);
	linux_system_call_table = lone_lisp_table_create(lone, 1024, lone_lisp_nil());

	lone_lisp_fill_linux_system_call_table(lone, linux_system_call_table);

	lone_lisp_module_set_and_export_c_string(lone, module, "argument-count",    parameters->argument_count);
	lone_lisp_module_set_and_export_c_string(lone, module, "arguments",         parameters->arguments);
	lone_lisp_module_set_and_export_c_string(lone, module, "environment",       parameters->environment);
	lone_lisp_module_set_and_export_c_string(lone, module, "auxiliary-vector",  parameters->auxiliary_vector);

	lone_lisp_module_set_and_export_c_string(lone, module, "system-call-table", linux_system_call_table);

	flags = (struct lone_lisp_function_flags) { .evaluate_arguments = true, .evaluate_result = false };
	lone_lisp_module_export_primitive(lone, module, "system-call",
			"linux_system_call", lone_lisp_primitive_linux_system_call, linux_system_call_table, flags);
}

static inline struct lone_lisp_optional_value
lone_lisp_value_to_linux_system_call_number(struct lone_lisp *lone,
		struct lone_lisp_value linux_system_call_table, struct lone_lisp_value value)
{
	struct lone_lisp_value number;

	switch (lone_lisp_type_of(value)) {
	case LONE_LISP_TAG_INTEGER:
		return (struct lone_lisp_optional_value) { .present = true, .value = value };
	case LONE_LISP_TAG_TEXT:
		value = lone_lisp_text_to_symbol(lone, value);
		__attribute__((fallthrough));
	case LONE_LISP_TAG_SYMBOL:
		number = lone_lisp_table_get(lone, linux_system_call_table, value);
		if (lone_lisp_is_integer(lone, number)) {
			return (struct lone_lisp_optional_value) { .present = true, .value = number };
		}
		__attribute__((fallthrough));
	case LONE_LISP_TAG_NIL:
	case LONE_LISP_TAG_FALSE:
	case LONE_LISP_TAG_TRUE:
	case LONE_LISP_TAG_BYTES:
	case LONE_LISP_TAG_MODULE:
	case LONE_LISP_TAG_FUNCTION:
	case LONE_LISP_TAG_PRIMITIVE:
	case LONE_LISP_TAG_CONTINUATION:
	case LONE_LISP_TAG_GENERATOR:
	case LONE_LISP_TAG_LIST:
	case LONE_LISP_TAG_VECTOR:
	case LONE_LISP_TAG_TABLE:
	case LONE_LISP_TAG_SHAPE:
		return (struct lone_lisp_optional_value) { .present = false, .value = value };
	default:
		__builtin_trap();
	}
}

static inline bool
lone_lisp_value_to_linux_system_call_argument(struct lone_lisp *lone,
		struct lone_lisp_value *value, long *number)
{
	switch (lone_lisp_type_of(*value)) {
	case LONE_LISP_TAG_NIL:
	case LONE_LISP_TAG_FALSE:
		*number = 0;
		return true;
	case LONE_LISP_TAG_TRUE:
		*number = 1;
		return true;
	case LONE_LISP_TAG_INTEGER:
		*number = (long) lone_lisp_integer_of(*value);
		return true;
	case LONE_LISP_TAG_BYTES:
	case LONE_LISP_TAG_TEXT:
	case LONE_LISP_TAG_SYMBOL:
		*number = (long) lone_lisp_bytes_of(lone, value).pointer;
		return true;
	case LONE_LISP_TAG_PRIMITIVE:
		*number = (long) lone_lisp_heap_value_of(lone, *value)->as.primitive.function;
		return true;
	case LONE_LISP_TAG_MODULE:
	case LONE_LISP_TAG_FUNCTION:
	case LONE_LISP_TAG_CONTINUATION:
	case LONE_LISP_TAG_GENERATOR:
	case LONE_LISP_TAG_LIST:
	case LONE_LISP_TAG_VECTOR:
	case LONE_LISP_TAG_TABLE:
	case LONE_LISP_TAG_SHAPE:
		return false;
	default:
		__builtin_trap();
	}
}

LONE_LISP_PRIMITIVE(linux_system_call)
{
	struct lone_lisp_value linux_system_call_table, arguments, number_value;
	struct lone_lisp_optional_value number_result;
	struct lone_lisp_value values[6]; /* must outlive args[] for inline symbol pointers */
	long result, number, args[6];
	unsigned char i, j;

	linux_system_call_table = lone_lisp_heap_value_of(lone, machine->applicable)->as.primitive.closure;

	switch (step) {
	case 0:

		arguments = lone_lisp_machine_pop_value(lone, machine);

		goto parse_arguments;

	case 1: /* resumed with replacement argument list */

		arguments = machine->value;

		if (!lone_lisp_list_is_proper(lone, arguments)) {
			/* cannot parse */
			return
				lone_lisp_signal_emit(
					lone,
					machine,
					1,
					lone->symbols.tags.type_error,
					arguments
				);
		}

		goto parse_arguments;

	case 2: /* resumed with replacement system call number */

		arguments    = lone_lisp_machine_pop_value(lone, machine);
		number_value = machine->value;

		goto validate_number;

	case 3: /* resumed with replacement system call argument */

		i            = lone_lisp_machine_pop_integer(lone, machine);
		arguments    = lone_lisp_machine_pop_value(lone,   machine);
		number_value = lone_lisp_machine_pop_value(lone,   machine);

		/* repopulate values[] with the validated prefix
		   then repopulate args[] again by converting them */
		for (j = i; j > 0; --j) {
			values[j - 1] = lone_lisp_machine_pop_value(lone, machine);
			if (!lone_lisp_value_to_linux_system_call_argument(lone, &values[j - 1], &args[j - 1])) {
				__builtin_trap();
			}
		}

		values[i] = machine->value;

		goto validate_argument;

	default:
		__builtin_trap();
	}

parse_arguments:

	if (lone_lisp_is_nil(arguments)) {
		/* need at least the system call number */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

	number_value = lone_lisp_list_first(lone, arguments);
	arguments = lone_lisp_list_rest(lone, arguments);

validate_number:

	number_result = lone_lisp_value_to_linux_system_call_number(lone, linux_system_call_table, number_value);

	if (!number_result.present) {
		lone_lisp_machine_push_value(lone, machine, arguments);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				2,
				lone->symbols.tags.type_error,
				number_value
			);
	}

	number_value = number_result.value;
	i = 0;

iterate_arguments:

	if (i >= 6) { goto check_extra_arguments; }

	if (lone_lisp_is_nil(arguments)) {
		values[i] = lone_lisp_nil();
		args[i] = 0;
		++i;
		goto iterate_arguments;
	}

	values[i] = lone_lisp_list_first(lone, arguments);

validate_argument:

	if (!lone_lisp_value_to_linux_system_call_argument(lone, &values[i], &args[i])) {
		for (j = 0; j < i; ++j) {
			lone_lisp_machine_push_value(lone, machine, values[j]);
		}
		lone_lisp_machine_push_value(lone, machine, number_value);
		lone_lisp_machine_push_value(lone, machine, arguments);
		lone_lisp_machine_push_integer(lone, machine, i);
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				3,
				lone->symbols.tags.type_error,
				values[i]
			);
	}

	arguments = lone_lisp_list_rest(lone, arguments);
	++i;
	goto iterate_arguments;

check_extra_arguments:

	if (!lone_lisp_is_nil(arguments)) {
		/* too many arguments given */
		return
			lone_lisp_signal_emit(
				lone,
				machine,
				1,
				lone->symbols.tags.arity_error,
				arguments
			);
	}

	number = lone_lisp_integer_of(number_value);

	result = linux_system_call_6(number, args[0], args[1], args[2], args[3], args[4], args[5]);

	lone_lisp_machine_push_value(lone, machine, lone_lisp_integer_create(result));
	return 0;
}
