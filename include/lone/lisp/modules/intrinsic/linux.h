/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef LONE_LISP_MODULES_INTRINSIC_LINUX_HEADER
#define LONE_LISP_MODULES_INTRINSIC_LINUX_HEADER

#include <lone/lisp/definitions.h>
#include <lone/lisp/types.h>
#include <lone/lisp/linux.h>

/* ╭────────────────────────┨ LONE / MODULE / LINUX ┠───────────────────────╮
   │                                                                        │
   │    Linux system calls and process parameters.                          │
   │                                                                        │
   ╰────────────────────────────────────────────────────────────────────────╯ */

void lone_lisp_modules_intrinsic_linux_initialize(struct lone_lisp *lone,
		const struct lone_lisp_linux_process_parameters *parameters);

LONE_LISP_PRIMITIVE(linux_system_call);

#endif /* LONE_LISP_MODULES_INTRINSIC_LINUX_HEADER */
