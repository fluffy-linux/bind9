/*
 * Copyright (C) Internet Systems Consortium, Inc. ("ISC")
 *
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, you can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * See the COPYRIGHT file distributed with this work for additional
 * information regarding copyright ownership.
 */

#pragma once

/*
 * A little wrapper around readline(), add_history() and free() to make using
 * the readline code simpler.
 */

#if defined(HAVE_READLINE_LIBEDIT)
#include <editline/readline.h>
#elif defined(HAVE_READLINE_EDITLINE)
#include <editline.h>
#elif defined(HAVE_READLINE_READLINE)
/* Prevent deprecated functions being declared. */
#define _FUNCTION_DEF 1
/* Ensure rl_message() gets prototype. */
#define USE_VARARGS   1
#define PREFER_STDARG 1
#include <readline/history.h>
#include <readline/readline.h>
#endif

#if !defined(HAVE_READLINE_LIBEDIT) && !defined(HAVE_READLINE_EDITLINE)

#include <stdio.h>
#include <stdlib.h>

#define RL_MAXCMD (128 * 1024)

static inline char *
plain_readline(const char *prompt) {
	char *line, *buf = malloc(RL_MAXCMD);
	fprintf(stdout, "%s", prompt);
	fflush(stdout);
	line = fgets(buf, RL_MAXCMD, stdin);
	if (line == NULL) {
		free(buf);
		return NULL;
	}
	return buf;
}

#if defined(HAVE_READLINE_READLINE)

/*
 * GNU Readline is opened for the first line that is typed.  Without it, a
 * line can't be edited, and there is no history.
 */
#include <dlfcn.h>
#include <stdint.h>

/* https://uapi-group.org/specifications/specs/elf_dlopen_metadata/ */
#define READLINE_SONAME "libreadline.so.8"
#define READLINE_NOTE                                             \
	"[{\"feature\":\"readline\","                             \
	"\"description\":\"Edit the lines typed, and history\","  \
	"\"priority\":\"recommended\",\"soname\":[\"" READLINE_SONAME \
	"\"]}]"
static const struct {
	uint32_t namesz, descsz, type;
	char vendor[4];
	char json[sizeof(READLINE_NOTE)];
} readline_note __attribute__((used, aligned(4), section(".note.dlopen"))) = {
	4, sizeof(READLINE_NOTE), 0x407c0c0a, "FDO", READLINE_NOTE
};

static __typeof__(readline) *late_readline;
static __typeof__(add_history) *late_add_history;

static inline char *
open_readline(const char *prompt) {
	void *lib = dlopen(READLINE_SONAME, RTLD_NOW);

	if (lib != NULL) {
		*(void **)&late_readline = dlsym(lib, "readline");
		*(void **)&late_add_history = dlsym(lib, "add_history");
	}
	if (late_readline == NULL || late_add_history == NULL) {
		late_readline = NULL;
		return plain_readline(prompt);
	}
	return late_readline(prompt);
}

#define readline(prompt) \
	(late_readline != NULL ? late_readline(prompt) : open_readline(prompt))
#define add_history(line)                       \
	do {                                    \
		if (late_readline != NULL) {    \
			late_add_history(line); \
		}                               \
	} while (0)

#else

#define readline(prompt) plain_readline(prompt)
#define add_history(line)

#endif
#endif
