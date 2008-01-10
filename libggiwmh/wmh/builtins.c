/* $Id: builtins.c,v 1.10 2008/01/08 13:38:13 pekberg Exp $
******************************************************************************

   Libggiwmh builtin targets bindings.

   Copyright (C) 2005 Eric Faurot	[eric.faurot@gmail.com]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include "config.h"
#include <ggi/gg.h>
#include <ggi/internal/wmh.h>
#include <ggi/internal/wmh_debug.h>
#include <string.h>


#ifdef BUILTIN_DISPLAY
extern struct gg_module WMH_pseudo_stubs;
#endif
#ifdef BUILTIN_DISPLAY_X
extern struct gg_module WMH_x;
#endif
#ifdef BUILTIN_DISPLAY_QUARTZ
extern struct gg_module WMH_quartz;
#endif
#ifdef BUILTIN_DISPLAY_VNC
extern struct gg_module WMH_vnc;
#endif
#ifdef BUILTIN_DISPLAY_DIRECTX
extern struct gg_module WMH_directx;
#endif


static struct gg_module *modules[] = {

#ifdef BUILTIN_DISPLAY
	&WMH_pseudo_stubs,
#endif
#ifdef BUILTIN_DISPLAY_X
	&WMH_x,
#endif
#ifdef BUILTIN_DISPLAY_QUARTZ
	&WMH_quartz,
#endif
#ifdef BUILTIN_DISPLAY_VNC
	&WMH_vnc,
#endif
#ifdef BUILTIN_DISPLAY_DIRECTX
	&WMH_directx,
#endif
	NULL
};



static int
WMHdl(int item, void **itemptr)
{
	struct gg_module ***modulesptr;

	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct gg_module ***)itemptr;
		*modulesptr = modules;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}

	return GGI_ENOTFOUND;
}


static void *
_builtins_get(void *_, const char *symbol)
{
	if(!strcmp(symbol, "WMHdl"))
		return (void *)WMHdl;
	DPRINT_LIBS("! builtin symbol '%s' not found\n",symbol);
	return NULL;
}

static struct gg_scope *_builtins;

void _ggiwmhInitBuiltins(void);
void _ggiwmhExitBuiltins(void);

void _ggiwmhInitBuiltins(void)
{
	_builtins = ggNewScope("@libggiwmh", NULL, &_builtins_get,  NULL);
}

void _ggiwmhExitBuiltins(void)
{
	ggDelScope(_builtins);
}

#ifndef HAVE_CONFFILE
const char const *_ggiwmhbuiltinconf[] = {
#include "builtins.inc"
	NULL
};
#endif /* HAVE_CONFFILE */
