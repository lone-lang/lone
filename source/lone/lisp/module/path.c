/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/module/path.h>

void lone_lisp_module_path_append(struct lone_lisp *lone, int directory)
{
	lone_lisp_vector_push(lone, lone->modules.path, lone_lisp_integer_create(directory));
}
