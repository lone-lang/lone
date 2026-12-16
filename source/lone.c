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

static void add_module_directory(struct lone_lisp *lone, char *path)
{
	long fd;

retry:
	fd = linux_openat(
		AT_FDCWD,
		(unsigned char *) path,
		O_PATH | O_DIRECTORY | O_CLOEXEC
	);

	if (fd >= 0) {
		lone_lisp_module_path_append(lone, fd);
		return;
	} else {
		switch (fd) {
		case -ENOENT:  return;
		case -EINTR:   goto retry;
		case -ENOTDIR: break;
		default:       break;
		}
	}

	/* failed to open module directory */
	linux_exit(-1);
}

static bool would_reuse_descriptor(int fd)
{
	return linux_fcntl(fd, F_GETFD, 0) == -EBADF;
}

long lone(int argc, char **argv, char **envp, struct lone_auxiliary_vector *auxv)
{
	struct lone_lisp_linux_process_parameters parameters;
	struct lone_lisp_reader reader;
	struct lone_system system;
	struct lone_lisp lone;
	bool program_follows;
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

	program_follows =
		lone_lisp_configure_from_embedded_segment(
			&lone,
			lone_auxiliary_vector_embedded_segment(auxv),
			&reader
		);

	if (!program_follows && would_reuse_descriptor(0)) {
		return 0;
	}

	add_module_directory(&lone, ".");

	if (program_follows) {
		lone_lisp_module_load_from_reader(
			&lone,
			lone_lisp_module_null(&lone),
			&reader
		);
	} else {
		lone_lisp_module_load_null_from_standard_input(&lone);
	}

	return 0;
}
