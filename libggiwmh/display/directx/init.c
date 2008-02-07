/* $Id: init.c,v 1.16 2008/01/03 20:25:58 cegger Exp $
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 2004 Peter Ekberg	[peda@lysator.liu.se]
   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]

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
#include "directxwmh.h"
#include <ggi/internal/wmh_debug.h>
#include <windows.h>

/* Dummy function which returns GGI_ENOFUNC */
static int
dummyfunc(void)
{
	return GGI_ENOFUNC;
}

static struct wmh_ops wmh_directx_ops = {
	GGIwmh_directx_move,
	GGIwmh_directx_resize,
	GGIwmh_directx_getpos,
	GGIwmh_directx_getsize,
	GGIwmh_directx_settitle,
	GGIwmh_directx_maximize,
	GGIwmh_directx_zorder,
	GGIwmh_directx_iconify,
	GGIwmh_directx_moveicon,
	GGIwmh_directx_seticontitle,
	GGIwmh_directx_allowresize,
	GGIwmh_directx_setflags,
	(wmhfunc_clipopen *) dummyfunc,
	(wmhfunc_clipclose *) dummyfunc,
	(wmhfunc_clipadd *) dummyfunc,
	(wmhfunc_clipaddcb *) dummyfunc,
	(wmhfunc_clipget *) dummyfunc
};

static int
WMH_directx_ggi_observer(void *arg, uint32_t msg, void *data)
{
	directx_priv *priv = arg;

	switch (msg) {
	case GGI_CMDCODE_CLOSE:
		{
			gii_event ev;

			if (!priv->inp)
				break;

			ev.any.size = sizeof(gii_fromapi_nodata_event);
			ev.any.type = evFromAPI;
			ev.fromapi.api_id = libggiwmh->id;
			ev.fromapi.code = GII_SLI_CODE_WMH_CLOSEREQUEST;
			ggControl(priv->inp->channel,
				GII_CMDCODE_INJECT_EVENT, &ev);
		}
		break;
	}
	return 0;
}

static int
WMH_directx_init(struct wmh_context *ctxt,
	const char *tgt, const char *args, void *argptr)
{
	directx_priv *priv = GGIDIRECTX_PRIV(ctxt->vis);

	DPRINT_LIBS("WMH_directx_init(%p, \"%s\", %p) called\n",
		ctxt->vis, args, argptr);

	ctxt->ops = &wmh_directx_ops;

	ctxt->priv = NULL;

	/* Cannot use WMH on a window which is in the root window. */
	if (priv->hParent == GetDesktopWindow())
	    return GGI_ENOMATCH;

	ctxt->priv = ggObserve(ctxt->vis->instance.channel,
		WMH_directx_ggi_observer, priv);

	/* window coords don't include window deco by default */
	ctxt->flags = 0x0;

	return 0;
}

static int
WMH_directx_exit(struct wmh_context *ctxt)
{
	if (ctxt->priv)
		ggDelObserver(ctxt->priv);

	return 0;
}

struct wmh_module_context WMH_directx = {
	GG_MODULE_INIT("display-directx-wmh", 0, 1, WMH_MODULE_CONTEXT),
	WMH_directx_init,
	WMH_directx_exit	
};

static struct wmh_module_context *_WMHdl_directx[] = {
	&WMH_directx,
	NULL
};


EXPORTFUNC
int WMHdl_directx(int item, void **itemptr);
int WMHdl_directx(int item, void **itemptr) {
	struct wmh_module_context ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct wmh_module_context ***)itemptr;
		*modulesptr = _WMHdl_directx;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
