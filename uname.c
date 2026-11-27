#define _GNU_SOURCE

#include <dlfcn.h>
#include <errno.h>
#include <stddef.h>
#include <stdatomic.h>
#include <string.h>
#include <sys/utsname.h>

typedef int (*uname_fn)(struct utsname *name);

static const struct utsname uname_stub = {
	.sysname = "Linux",
	.nodename = "",
	.release = "6.6.89",
	.version = "",
	.machine = "",
	.domainname = "",
};

static void copy_if_not_empty(char *destination, const char *source, size_t size) {
	if (source[0] != '\0')
		memcpy(destination, source, size);
}

static _Atomic(uname_fn) real_uname;

__attribute__((visibility("default"))) int uname(struct utsname *name) {
	uname_fn function = atomic_load_explicit(&real_uname, memory_order_acquire);

	if (function == NULL) {
		int saved_errno = errno;
		void *symbol = dlsym(RTLD_NEXT, "uname");

		if (symbol == NULL) {
			errno = ENOSYS;
			return -1;
		}

		function = (uname_fn)symbol;
		atomic_store_explicit(&real_uname, function, memory_order_release);
		errno = saved_errno;
	}

	int result = function(name);
	if (result == 0) {
		copy_if_not_empty(name->sysname, uname_stub.sysname, sizeof(name->sysname));
		copy_if_not_empty(name->nodename, uname_stub.nodename, sizeof(name->nodename));
		copy_if_not_empty(name->release, uname_stub.release, sizeof(name->release));
		copy_if_not_empty(name->version, uname_stub.version, sizeof(name->version));
		copy_if_not_empty(name->machine, uname_stub.machine, sizeof(name->machine));
		copy_if_not_empty(name->domainname, uname_stub.domainname, sizeof(name->domainname));
	}

	return result;
}
