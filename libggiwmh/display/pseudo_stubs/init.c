/* $Id: init.c,v 1.21 2008/01/03 20:25:58 cegger Exp $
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


/* Dummy function which returns GGI_ENOFUNC */
static int
dummyfunc(void)
{
	return GGI_ENOFUNC;
}

static struct wmh_ops wmh_pseudo_ops = {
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
	(wmhfunc_clipopen *) dummyfunc,
	(wmhfunc_clipclose *) dummyfunc,
	(wmhfunc_clipadd *) dummyfunc,
	(wmhfunc_clipaddcb *) dummyfunc,
	(wmhfunc_clipget *) dummyfunc
};

static int
WMH_pseudo_stubs_exit(struct wmh_context *ctxt)
{
	struct pseudo_priv *priv = ctxt->priv;

	if (!priv)
		return 0;

	if (priv->parent_stem) {
		ggiWmhDetach(priv->parent_stem);
		priv->parent_stem = NULL;
	}

	free(ctxt->priv);
	ctxt->priv = NULL;

	return 0;
}


static int
WMH_pseudo_stubs_init(struct wmh_context *ctxt,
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
	priv->parent = WMH_CONTEXT(priv->parent_stem);
	LIB_ASSERT(priv->parent, "priv->parent == NULL\n");

	ctxt->ops = &wmh_pseudo_ops;

	ctxt->flags = _ggiWmhGetFlags(priv->parent);

	ctxt->priv = priv;
	return 0;
}


struct wmh_module_context WMH_pseudo_stubs = {
	GG_MODULE_INIT("generic-pseudo-stubs-wmh", 0, 1, WMH_MODULE_CONTEXT),
	WMH_pseudo_stubs_init,
	WMH_pseudo_stubs_exit
};

static struct wmh_module_context *_WMHdl_pseudo_stubs[] = {
	&WMH_pseudo_stubs,
	NULL
};


EXPORTFUNC
int WMHdl_pseudo_stubs(int item, void **itemptr);
int WMHdl_pseudo_stubs(int item, void **itemptr) {
	struct wmh_module_context ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct wmh_module_context ***)itemptr;
		*modulesptr = _WMHdl_pseudo_stubs;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
