/*
    parted - a frontend to libparted
    Copyright (C) 1999-2002, 2006-2014, 2019-2023, 2026 Free Software
    Foundation, Inc.

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/* Lines read with readline: all of parted that calls it.  It is a library of
   its own, which ui.c opens when somebody types the commands.  */

#include <config.h>

#ifdef HAVE_LIBREADLINE

#include <stdio.h>
#include <string.h>

#ifdef HAVE_TERMCAP_H
#include <termcap.h>
#else
extern int tgetnum (char* key);
#endif

#include <readline/readline.h>
#include <readline/history.h>

#include "line-editor.h"

#if ENABLE_NLS
#  include <libintl.h>
#  define _(String) dgettext (PACKAGE, String)
#else
#  define _(String) (String)
#endif /* ENABLE_NLS */

static rl_compentry_func_t *complete_word;

/* completion function for readline() */
static char**
complete_function (const char* text, int start, int end)
{
        return rl_completion_matches (text, complete_word);
}

static void
_init (char *(*complete) (const char *text, int state))
{
        complete_word = complete;
        rl_initialize ();
        rl_attempted_completion_function = complete_function;
}

static void
_add_history_unique (const char* line)
{
        HIST_ENTRY*    last_entry = current_history ();
        if (!strlen (line))
                return;
        if (!last_entry || strcmp (last_entry->line, line))
                add_history ((char*) line);
}

/* Prints command history, to be used before aborting */
static void
_dump_history (void)
{
        int             i = 0;
        HIST_ENTRY**    all_entries = history_list ();

        fputs (_("\nCommand History:\n"), stdout);
        while (all_entries[i]) {
                puts(all_entries[i++]->line);
        }
}

static char *
_read (const char *prompt)
{
        char *line = readline (prompt);

        if (line)
                _add_history_unique (line);
        return line;
}

static int
_width (void)
{
/* HACK: don't specify termcap separately - it'll annoy the users. */
        return tgetnum ((char *) "co");
}

struct line_editor const line_editor = {
        .init = _init,
        .read = _read,
        .dump_history = _dump_history,
        .width = _width,
};

#endif /* HAVE_LIBREADLINE */
