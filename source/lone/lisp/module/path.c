/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/module/path.h>

#include <lone/linux.h>

void lone_lisp_module_path_append(struct lone_lisp *lone, int directory)
{
	lone_lisp_vector_push(lone, lone->modules.path, lone_lisp_integer_create(directory));
}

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

void lone_lisp_module_path_initialize(struct lone_lisp *lone, struct lone_lisp_value paths)
{
	if (lone_lisp_is_nil(paths)) {
		add_module_directory(lone, ".");
		return;
	}

	if (lone_lisp_vector_count(lone, paths)) {
		/* not implemented yet */ linux_exit(-1);
	}
}
