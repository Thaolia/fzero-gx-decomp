#ifndef REL_MODULE_H
#define REL_MODULE_H

/* REL entry points. A module image read from the disc carries the addresses of its _prolog,
 * _epilog and _unresolved at 0x34/0x38/0x3C, which OSLink fills in on the console. A port links
 * every module statically: there is nothing to relocate, and those 32-bit fields cannot hold its
 * addresses, so outside __MWERKS__ the entry point comes from the platform layer, which knows the
 * linked modules by the image's REL id. The image is still read and passed to OSLink. */

typedef void (*fzgx_module_fn)(void);

#define FZGX_MODULE_PROLOG 0
#define FZGX_MODULE_EPILOG 1
#define FZGX_MODULE_UNRESOLVED 2

#ifdef __MWERKS__
#define FZGX_MODULE_ENTRY(type, image, which, field) (field)
#else
fzgx_module_fn fzgx_platform_module_entry(const void *module_image, int which);
#define FZGX_MODULE_ENTRY(type, image, which, field) ((type)fzgx_platform_module_entry((image), (which)))
#endif

#endif
