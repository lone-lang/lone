/* SPDX-License-Identifier: AGPL-3.0-or-later */

/* ╭─────────────────────────────┨ LONE LISP ┠──────────────────────────────╮
   │                                                                        │
   │                       The standalone Linux Lisp                        │
   │                                                                        │
   ╰────────────────────────────────────────────────────────────────────────╯ */

#include <lone.h>

#include <lone/system.h>
#include <lone/auxiliary_vector.h>
#include <lone/linux.h>

#include <lone/lisp.h>
#include <lone/lisp/definitions.h>
#include <lone/lisp/types.h>

#include <lone/lisp/linux.h>
#include <lone/lisp/segment.h>
#include <lone/lisp/module.h>
#include <lone/lisp/module/path.h>
#include <lone/lisp/modules/intrinsic.h>

/* ╭───────────────────────┨ LONE LISP ENTRY POINT ┠────────────────────────╮
   │                                                                        │
   │    Linux places argument, environment and auxiliary value arrays       │
   │    on the stack before jumping to the entry point of the process.      │
   │    Architecture-specific code collects this data and passes it to      │
   │    the lone function which begins execution of the lisp code.          │
   │                                                                        │
   │    During early initialization, lone has no dynamic memory             │
   │    allocation capabilities and so this function statically             │
   │    allocates 64 KiB of memory for the early bootstrapping process.     │
   │                                                                        │
   ╰────────────────────────────────────────────────────────────────────────╯ */

#include <lone/architecture/linux/entry.c>

static bool would_reuse_descriptor(int fd)
{
	return linux_fcntl(fd, F_GETFD, 0) == -EBADF;
}

long lone(int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	struct lone_lisp_linux_process_parameters parameters;
	lone_elf_native_segment *native_segment;
	struct lone_lisp_segment segment;
	struct lone_system system;
	struct lone_lisp lone;
	void *stack;

	stack = __builtin_frame_address(0);

	lone_system_initialize(&system, auxv);
	lone_lisp_initialize(&lone, &system, stack);

	lone_lisp_linux_process_parameters_initialize(
		&lone,
		&parameters,
		argc,
		argv,
		envp,
		auxv
	);

	lone_lisp_modules_intrinsic_initialize(&lone, &parameters);

	native_segment = lone_auxiliary_vector_embedded_segment(auxv);
	lone_lisp_segment_decode_descriptor(&lone, &segment, native_segment);

	if (!segment.program.follows && would_reuse_descriptor(0)) {
		return 0;
	}

	lone.modules.embedded = segment.modules;
	lone_lisp_module_path_initialize(&lone, segment.path, parameters.environment);

	if (segment.program.follows) {
		lone_lisp_module_load_from_reader(
			&lone,
			lone_lisp_module_null(&lone),
			&segment.program.reader
		);
	} else {
		lone_lisp_module_load_null_from_standard_input(&lone);
	}

	return 0;
}
