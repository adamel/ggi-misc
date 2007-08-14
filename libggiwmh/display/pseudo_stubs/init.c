/* $Id: init.c,v 1.18 2007/08/14 11:14:12 pekberg Exp $
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 2004 Peter Ekberg	[peda@lysator.liu.se]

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

#include <stdio.h>

#include "config.h"
#include "pseudostubswmh.h"
#include <ggi/internal/wmh_debug.h>


static struct wmh_window_ops wmh_pseudo_ops = {
	WMH_pseudo_stubs_move,
	WMH_pseudo_stubs_resize,
	WMH_pseudo_stubs_getpos,
	WMH_pseudo_stubs_getsize,
	WMH_pseudo_stubs_settitle,
	WMH_pseudo_stubs_maximize,
	WMH_pseudo_stubs_zorder,
	WMH_pseudo_stubs_iconify,
	WMH_pseudo_stubs_moveicon,
	WMH_pseudo_stubs_seticontitle,
	WMH_pseudo_stubs_allowresize,
	WMH_pseudo_stubs_setflags,
};

static int
WMH_pseudo_stubs_exit(struct wmh_window *win)
{
	struct pseudo_priv *priv = win->priv;

	if (!priv)
		return 0;

	if (priv->parent_stem) {
		ggiWmhDetach(priv->parent_stem);
		priv->parent_stem = NULL;
	}

	free(win->priv);
	win->priv = NULL;

	return 0;
}


static int
WMH_pseudo_stubs_init(struct wmh_window *win,
	const char *target, const char *args, void *argptr)
{
	struct pseudo_priv *priv;

	priv = malloc(sizeof(*priv));
	if (!priv)
		return GGI_ENOMEM;

	sscanf(args, "%p", (void **)&priv->parent_stem);
	if (!priv->parent_stem) {
		free(priv);
		return GGI_EARGREQ;
	}

	ggiWmhAttach(priv->parent_stem);
	priv->parent = WMH_WINDOW(priv->parent_stem);
	LIB_ASSERT(priv->parent, "priv->parent == NULL\n");

	win->ops = &wmh_pseudo_ops;

	win->flags = ggiWmhGetFlags(priv->parent_stem);

	win->priv = priv;
	return 0;
}


struct wmh_module_window WMH_pseudo_stubs = {
	GG_MODULE_INIT("generic-pseudo-stubs-wmh", 0, 1, WMH_MODULE_WINDOW),
	WMH_pseudo_stubs_init,
	WMH_pseudo_stubs_exit
};

static struct wmh_module_window *_WMHdl_pseudo_stubs[] = {
	&WMH_pseudo_stubs,
	NULL
};


EXPORTFUNC
int WMHdl_pseudo_stubs(int item, void **itemptr);
int WMHdl_pseudo_stubs(int item, void **itemptr) {
	struct wmh_module_window ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct wmh_module_window ***)itemptr;
		*modulesptr = _WMHdl_pseudo_stubs;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
