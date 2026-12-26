#ifndef HAD_CONFIG_H
#define HAD_CONFIG_H
/* zipint.h includes config.h before zip.h, and the integer typedefs it needs
   (zip_int8_t, ...) live in zipconf.h.  Pull it in first, guarded exactly as
   upstream's generated config.h does. */
#ifndef _HAD_ZIPCONF_H
#include "zipconf.h"
#endif
/* Filled in by hand from libzip 1.12.1's config.h.in, for Linux and macOS.
   bzip2, lzma and zstd are off.  build.zig defines the crypto macros. */
#define ENABLE_FDOPEN 1
#define HAVE_FILENO 1
#define HAVE_FCHMOD 1
#define HAVE_FSEEKO 1
#define HAVE_FTELLO 1
#define HAVE_LOCALTIME_R 1
/* On Linux, random bytes come from OpenSSL. */
#ifdef __APPLE__
#define HAVE_ARC4RANDOM 1
#endif
#define HAVE_MKSTEMP 1
#define HAVE_SNPRINTF 1
#define HAVE_STRCASECMP 1
#define HAVE_STRDUP 1
#define HAVE_STRTOLL 1
#define HAVE_STRTOULL 1
#define HAVE_STRUCT_TM_TM_ZONE 1
#define HAVE_STDBOOL_H 1
#define HAVE_STRINGS_H 1
#define HAVE_UNISTD_H 1
#define HAVE_DIRENT_H 1
#define SIZEOF_OFF_T 8
#define SIZEOF_SIZE_T 8
#endif /* HAD_CONFIG_H */
