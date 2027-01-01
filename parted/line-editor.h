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

#ifndef LINE_EDITOR_H_INCLUDED
#define LINE_EDITOR_H_INCLUDED

/* What line-editor.c, a library that ui.c opens, does for it with
   readline.  */
struct line_editor {
        /* COMPLETE returns one match of TEXT at a call, the first for
           STATE 0, and then NULL.  */
        void (*init) (char *(*complete) (const char *text, int state));
        char *(*read) (const char *prompt);
        void (*dump_history) (void);
        int (*width) (void);
};

#endif /* LINE_EDITOR_H_INCLUDED */
