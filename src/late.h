/* Libraries opened when they are first wanted.

This file is part of GNU Wget.

GNU Wget is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 3 of the License, or (at
your option) any later version.  */

#ifndef LATE_H
#define LATE_H

/* Says in the program, in a section .note.dlopen, that FEATURE wants the
   library SONAME:
   https://uapi-group.org/specifications/specs/elf_dlopen_metadata/ */
#define LATE_NOTE(feature, description, soname) \
  LATE_NOTE_ (feature, "[{\"feature\":\"" #feature "\"," \
              "\"description\":\"" description "\"," \
              "\"priority\":\"recommended\",\"soname\":[\"" soname "\"]}]")
#define LATE_NOTE_(feature, json_) \
  static const struct \
  { \
    unsigned int namesz, descsz, type; \
    char vendor[4]; \
    char json[sizeof (json_)]; \
  } late_note_##feature \
    __attribute__ ((used, aligned (4), section (".note.dlopen"))) \
    = { 4, sizeof (json_), 0x407c0c0a, "FDO", json_ }

/* A pointer to the library's function F, and its value.  */
#define LATE_DECLARE(f) static __typeof__ (f) *late_##f;
#define LATE_GET(f) *(void **) &late_##f = late_function (lib, #f);

/* Without the library, or a function of it, wget ends and says why.  */
void *late_library (const char *soname);
void *late_function (void *lib, const char *name);

#endif /* LATE_H */
