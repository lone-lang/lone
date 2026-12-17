/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <lone/lisp/module/path.h>
#include <lone/lisp/utilities.h>

#include <lone/memory/allocator.h>
#include <lone/linux.h>

void lone_lisp_module_path_append(struct lone_lisp *lone, int directory)
{
	lone_lisp_vector_push(lone, lone->modules.path, lone_lisp_integer_create(directory));
}

static bool is_valid_path_component(struct lone_lisp *lone, struct lone_lisp_value component)
{
	struct lone_bytes bytes;
	size_t i;

	if (!lone_lisp_is_text(lone, component) && !lone_lisp_is_bytes(lone, component)) {
		/* neither text nor bytes */ return false;
	}

	bytes = lone_lisp_bytes_of(lone, &component);
	if (!bytes.count) { /* empty path component */ return false; }

	for (i = 0; i < bytes.count; ++i) {
		if (!bytes.pointer[i]) { return /* contains NUL */ false; }
	}

	return true;
}

static int open_directory(struct lone_lisp *lone, struct lone_lisp_value components)
{
	struct lone_lisp_value slash;
	struct lone_bytes directory;
	long fd;

	slash = lone_lisp_intern_c_string(lone, "/");
	directory = lone_lisp_join(lone, slash, components, lone_lisp_has_bytes);

	do {
		fd = linux_openat(
			AT_FDCWD,
			directory.pointer,
			O_PATH | O_DIRECTORY | O_CLOEXEC
		);

	} while (fd == -EINTR);

	lone_memory_deallocate(lone->system, directory.pointer, directory.count + 1, 1, 1);
	return (int) fd;
}

int lone_lisp_module_path_open(struct lone_lisp *lone,
		struct lone_lisp_value entry, struct lone_lisp_value environment)
{
	struct lone_lisp_value head, component, components, tail;
	struct lone_bytes name;
	bool has_variables = false;

	if (lone_lisp_is_nil(entry)) { return -EINVAL; }

	if (!lone_lisp_is_list(lone, entry)) {
		if (!is_valid_path_component(lone, entry)) { return -EINVAL; }
		return open_directory(lone, lone_lisp_list_create(lone, entry, lone_lisp_nil()));
	}

	/* validate the whole entry even if variable is missing */
	for (head = entry; !lone_lisp_is_nil(head); head = lone_lisp_list_rest(lone, head)) {
		if (!lone_lisp_is_list(lone, head)) { /* improper list */ return -EINVAL; }
		component = lone_lisp_list_first(lone, head);
		if (lone_lisp_is_symbol(lone, component)) { has_variables = true; }
		else if (!is_valid_path_component(lone, component)) { return -EINVAL; }
	}

	if (!has_variables) { return open_directory(lone, entry); }
	if (!lone_lisp_is_table(lone, environment)) { return -EINVAL; }

	components = tail = lone_lisp_nil();
	for (head = entry; !lone_lisp_is_nil(head); head = lone_lisp_list_rest(lone, head)) {
		component = lone_lisp_list_first(lone, head);

		if (lone_lisp_is_symbol(lone, component)) {
			name = lone_lisp_bytes_of(lone, &component);
			component = lone_lisp_table_get_by_bytes(lone, environment, name);

			if (lone_lisp_is_nil(component)) { return -ENOENT; }
			if (!lone_lisp_is_bytes(lone, component)) { return -EINVAL; }
			if (!lone_lisp_bytes_of(lone, &component).count) { return -ENOENT; }
			if (!is_valid_path_component(lone, component)) { return -EINVAL; }
		}

		lone_lisp_list_append(lone, &components, &tail, component);
	}

	return open_directory(lone, components);
}

static void append_entry(struct lone_lisp *lone,
		struct lone_lisp_value entry, struct lone_lisp_value environment)
{
	int fd = lone_lisp_module_path_open(lone, entry, environment);

	if (fd == -ENOENT) { return; }
	if (fd < 0) { /* failed to open module directory */ linux_exit(-1); }

	lone_lisp_module_path_append(lone, fd);
}

void lone_lisp_module_path_initialize(struct lone_lisp *lone,
		struct lone_lisp_value paths, struct lone_lisp_value environment)
{
	struct lone_lisp_value entry;
	size_t i;

	if (lone_lisp_is_nil(paths)) {
		append_entry(lone, lone_lisp_text_from_c_string(lone, "."), environment);
		return;
	}

	LONE_LISP_VECTOR_FOR_EACH(lone, entry, paths, i) {
		append_entry(lone, entry, environment);
	}
}
