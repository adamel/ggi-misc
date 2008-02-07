/* $Id: init.c,v 1.1 2008/01/08 13:38:12 pekberg Exp $
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 2008 Peter Rosin	[peda@lysator.liu.se]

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
#include "vncwmh.h"
#include <ggi/internal/wmh_debug.h>


/* Dummy function which returns GGI_ENOFUNC */
static int
dummyfunc(void)
{
	return GGI_ENOFUNC;
}

static struct wmh_ops wmh_vnc_ops = {
	(wmhfunc_move *) dummyfunc,
	(wmhfunc_resize *) dummyfunc,
	(wmhfunc_getpos *) dummyfunc,
	(wmhfunc_getsize *) dummyfunc,
	WMH_vnc_settitle,
	(wmhfunc_maximize *) dummyfunc,
	(wmhfunc_zorder *) dummyfunc,
	(wmhfunc_iconify *) dummyfunc,
	(wmhfunc_moveicon *) dummyfunc,
	(wmhfunc_seticontitle *) dummyfunc,
	(wmhfunc_allowresize *) dummyfunc,
	WMH_vnc_setflags,
	(wmhfunc_clipopen *) dummyfunc,
	(wmhfunc_clipclose *) dummyfunc,
	(wmhfunc_clipadd *) dummyfunc,
	(wmhfunc_clipaddcb *) dummyfunc,
	(wmhfunc_clipget *) dummyfunc
};

static int
WMH_vnc_exit(struct wmh_context *ctxt)
{
	if (ctxt->priv)
		ggDelObserver(ctxt->priv);

	return 0;
}


static int
vnc_observer(void *arg, uint32_t msg, void *data)
{
	return 0;
}


static int
WMH_vnc_init(struct wmh_context *ctxt,
	const char *target, const char *args, void *argptr)
{
	ggi_vnc_priv *priv = VNC_PRIV(ctxt->vis);

	DPRINT_LIBS("WMH_vnc_init(%p, \"%s\", %p) called\n",
		ctxt->vis, args, argptr);

	ctxt->ops = &wmh_vnc_ops;

	ctxt->priv = ggObserve(ctxt->vis->instance.channel,
		vnc_observer, priv);

	ctxt->flags = 0x0;

	return 0;
}


struct wmh_module_context WMH_vnc = {
	GG_MODULE_INIT("display-vnc-wmh", 0, 1, WMH_MODULE_CONTEXT),
	WMH_vnc_init,
	WMH_vnc_exit
};

static struct wmh_module_context *_WMHdl_vnc[] = {
	&WMH_vnc,
	NULL
};


EXPORTFUNC
int WMHdl_vnc(int item, void **itemptr);
int WMHdl_vnc(int item, void **itemptr) {
	struct wmh_module_context ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct wmh_module_context ***)itemptr;
		*modulesptr = _WMHdl_vnc;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
