/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef LONE_LISP_MODULE_PATH_HEADER
#define LONE_LISP_MODULE_PATH_HEADER

#include <lone/lisp/types.h>

/* Open and retain file descriptors
 * to all module search path directories.
 * Meant to be called once at startup.
 */
void lone_lisp_module_path_initialize(struct lone_lisp *lone,
		struct lone_lisp_value paths, struct lone_lisp_value environment);

/* Open one module search path directory.
 * Returns a directory file descriptor
 * or a negative errno. Missing or empty
 * environment variables have the same
 * effect as a missing directory.
 */
int lone_lisp_module_path_open(struct lone_lisp *lone,
		struct lone_lisp_value entry, struct lone_lisp_value environment);

/* Retain an open directory descriptor in search order. */
void lone_lisp_module_path_append(struct lone_lisp *lone, int directory);

#endif /* LONE_LISP_MODULE_PATH_HEADER */
