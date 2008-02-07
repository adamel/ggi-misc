/* $Id: init.c,v 1.25 2008/01/03 20:25:59 cegger Exp $
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 2004-2007 Christoph Egger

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
#include "quartzwmh.h"
#include <ggi/internal/wmh_debug.h>


/* Dummy function which returns GGI_ENOFUNC */
static int
dummyfunc(void)
{
	return GGI_ENOFUNC;
}

static struct wmh_ops wmh_quartz_ops = {
	WMH_quartz_move,
	WMH_quartz_resize,
	WMH_quartz_getpos,
	WMH_quartz_getsize,
	WMH_quartz_settitle,
	WMH_quartz_maximize,
	WMH_quartz_zorder,
	WMH_quartz_iconify,
	WMH_quartz_moveicon,
	WMH_quartz_seticontitle,
	WMH_quartz_allowresize,
	WMH_quartz_setflags,
	(wmhfunc_clipopen *) dummyfunc,
	(wmhfunc_clipclose *) dummyfunc,
	(wmhfunc_clipadd *) dummyfunc,
	(wmhfunc_clipaddcb *) dummyfunc,
	(wmhfunc_clipget *) dummyfunc
};


static int
WMH_quartz_exit(struct wmh_context *ctxt)
{
	struct ggiwmh_quartz_priv *priv = ctxt->priv;

	DPRINT_LIBS("GGIclose(%p) called\n", ctxt);

	/* This function is called twice */
	if (priv != NULL) {
		DPRINT("unregister listener %p\n", priv->observ);
		ggDelObserver(priv->observ);
		free(priv);
		ctxt->priv = NULL;
	}

	return GGI_OK;
}

static int
WMH_quartz_init(struct wmh_context *ctxt,
	const char *tgt, const char *args, void *argptr)
{
	ggi_quartz_priv *ggi_qzpriv = QUARTZ_PRIV(ctxt->vis);
	struct ggiwmh_quartz_priv *ggiwmh_qzpriv = NULL;

	DPRINT_LIBS("GGIopen(%p, \"%s\", %p) called\n",
		ctxt->vis, args, argptr);

	ctxt->ops = &wmh_quartz_ops;

	LIB_ASSERT(ctxt->priv == NULL, "GGIopen() called the second time?\n");

	ggiwmh_qzpriv = calloc(1, sizeof(struct ggiwmh_quartz_priv));
	if (ggiwmh_qzpriv == NULL) {
		return GGI_ENOMEM;
	}
	ctxt->priv = ggiwmh_qzpriv;

	/* window coords don't include window deco by default */
	ctxt->flags = 0x0;

	if (ggi_qzpriv->inp != NULL) {
		ggiwmh_qzpriv->observ = ggObserve(ggi_qzpriv->inp->channel,
			_WMH_quartz_listener, ctxt);
	}

	return 0;
}


struct wmh_module_context WMH_quartz = {
	GG_MODULE_INIT("display-quartz-wmh", 0, 1, WMH_MODULE_CONTEXT),
	WMH_quartz_init,
	WMH_quartz_exit
};

static struct wmh_module_context *_WMHdl_quartz[] = {
	&WMH_quartz,
	NULL
};


EXPORTFUNC
int WMHdl_quartz(int item, void **itemptr);
int WMHdl_quartz(int item, void **itemptr) {
	struct wmh_module_context ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct wmh_module_context ***)itemptr;
		*modulesptr = _WMHdl_quartz;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
