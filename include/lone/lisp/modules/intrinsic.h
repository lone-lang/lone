/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef LONE_LISP_MODULES_INTRINSIC_HEADER
#define LONE_LISP_MODULES_INTRINSIC_HEADER

#include <lone/lisp/types.h>
#include <lone/lisp/linux.h>

/* ╭─────────────────────┨ LONE / MODULES / INTRINSIC ┠─────────────────────╮
   │                                                                        │
   │    Initialization for built-in modules with essential functionality.   │
   │                                                                        │
   ╰────────────────────────────────────────────────────────────────────────╯ */

void lone_lisp_modules_intrinsic_initialize(struct lone_lisp *lone,
		const struct lone_lisp_linux_process_parameters *parameters);

#endif /* LONE_LISP_MODULES_INTRINSIC_HEADER */
