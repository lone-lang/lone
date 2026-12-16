/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/module/path.h>

#include <lone/linux.h>

void lone_lisp_module_path_append(struct lone_lisp *lone, int directory)
{
	lone_lisp_vector_push(lone, lone->modules.path, lone_lisp_integer_create(directory));
}

static int open_directory(char *path)
{
	long fd;

	do {
		fd = linux_openat(
			AT_FDCWD,
			(unsigned char *) path,
			O_PATH | O_DIRECTORY | O_CLOEXEC
		);

	} while (fd == -EINTR);

	return (int) fd;
}

static void append_entry(struct lone_lisp *lone, char *path)
{
	int fd = open_directory(path);

	if (fd == -ENOENT) { return; }
	if (fd < 0) { /* failed to open module directory */ linux_exit(-1); }

	lone_lisp_module_path_append(lone, fd);
}

void lone_lisp_module_path_initialize(struct lone_lisp *lone, struct lone_lisp_value paths)
{
	if (lone_lisp_is_nil(paths)) {
		append_entry(lone, ".");
		return;
	}

	if (lone_lisp_vector_count(lone, paths)) {
		/* not implemented yet */ linux_exit(-1);
	}
}
