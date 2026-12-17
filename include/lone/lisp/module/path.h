/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef LONE_LISP_MODULE_PATH_HEADER
#define LONE_LISP_MODULE_PATH_HEADER

#include <lone/lisp/types.h>

void lone_lisp_module_path_initialize(struct lone_lisp *lone,
		struct lone_lisp_value paths);

/* Retain an open directory descriptor in search order. */
void lone_lisp_module_path_append(struct lone_lisp *lone, int directory);

#endif /* LONE_LISP_MODULE_PATH_HEADER */
