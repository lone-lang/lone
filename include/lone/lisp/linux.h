/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef LONE_LISP_LINUX_HEADER
#define LONE_LISP_LINUX_HEADER

#include <lone/types.h>
#include <lone/lisp/types.h>

struct lone_lisp_linux_process_parameters {
	struct lone_lisp_value argument_count;
	struct lone_lisp_value arguments;
	struct lone_lisp_value environment;
	struct lone_lisp_value auxiliary_vector;
};

/* borrows process strings and hardware capability words from the initial stack */
void lone_lisp_linux_process_parameters_initialize(struct lone_lisp *lone,
		struct lone_lisp_linux_process_parameters *parameters,
		int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv);

#endif /* LONE_LISP_LINUX_HEADER */
