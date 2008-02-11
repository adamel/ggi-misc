/* $Id: init.c,v 1.19 2008/02/08 00:33:57 pekberg Exp $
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
	GGIwmh_directx_clipopen,
	GGIwmh_directx_clipclose,
	GGIwmh_directx_clipadd,
	GGIwmh_directx_clipaddcb,
	GGIwmh_directx_clipget
};

static int
WMH_directx_ggi_observer(void *arg, uint32_t msg, void *data)
{
	struct wmh_context *ctxt = arg;
	directx_priv *priv = GGIDIRECTX_PRIV(ctxt->vis);
	uint32_t code = 0;

	switch (msg) {
	case GGI_CMDCODE_CLOSE:
		code = GII_SLI_CODE_WMH_CLOSEREQUEST;
		break;

	case GGI_DIRECTX_CLIPBOARDUPDATE:
		code = GII_SLI_CODE_WMH_CLIPBOARD_CHANGE;
		break;

	case GGI_DIRECTX_RENDERCLIPBOARD:
		{
		struct ggi_directx_cmddata_render_cb *format = data;
		GGIwmh_directx_cliprender(ctxt, format->format);
		}
		break;

	case GGI_DIRECTX_DESTROYCLIPBOARD:
		if (GetClipboardOwner() == priv->hWnd)
			/* I'm still the owner... */
			return 0;
		code = GII_SLI_CODE_WMH_CLIPBOARD_DESTROY;
		break;
	}

	if (code) {
		gii_event ev;

		if (!priv->inp)
			return 0;

		ev.any.size = sizeof(gii_fromapi_nodata_event);
		ev.any.type = evFromAPI;
		ev.fromapi.api_id = libggiwmh->id;
		ev.fromapi.code = code;
		ggControl(priv->inp->channel,
			GII_CMDCODE_INJECT_EVENT, &ev);
	}

	return 0;
}

static int
WMH_directx_init(struct wmh_context *ctxt,
	const char *tgt, const char *args, void *argptr)
{
	directx_priv *priv = GGIDIRECTX_PRIV(ctxt->vis);
	struct wmh_dx_priv *wmh_priv;

	DPRINT_LIBS("WMH_directx_init(%p, \"%s\", %p) called\n",
		ctxt->vis, args, argptr);

	/* Cannot use WMH on a window which is in the root window. */
	if (priv->hParent == GetDesktopWindow()) {
		DPRINT_LIBS("in root window, disable wmh\n");
		return GGI_ENOMATCH;
	}

	wmh_priv = calloc(1, sizeof(*wmh_priv));
	if (!wmh_priv)
		return GGI_ENOMEM;
	ctxt->priv = wmh_priv;

	ctxt->ops = &wmh_directx_ops;

	wmh_priv->observer = ggObserve(ctxt->vis->instance.channel,
		WMH_directx_ggi_observer, ctxt);
	INIT_REG_CLIP_TYPES(wmh_priv);
	INIT_CALLBACKS(wmh_priv);

	/* window coords don't include window deco by default */
	ctxt->flags = 0x0;

	DPRINT_LIBS("WMH_directx_init success\n");
	return GGI_OK;
}

static int
WMH_directx_exit(struct wmh_context *ctxt)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;

	if (!wmh_priv)
		return GGI_OK;

	if (wmh_priv->observer)
		ggDelObserver(wmh_priv->observer);

	while (FIRST_REG_CLIP_TYPE(wmh_priv)) {
		struct wmh_dx_clipboard_type *type;
		type = FIRST_REG_CLIP_TYPE(wmh_priv);
		DEL_HEAD_REG_CLIP_TYPE(wmh_priv);
		free(type->mime_type);
		free(type);
	}

	while (FIRST_CALLBACK(wmh_priv)) {
		struct wmh_dx_callback *cb;
		cb = FIRST_CALLBACK(wmh_priv);
		DEL_HEAD_CALLBACK(wmh_priv);
		free(cb->mime_type);
		free(cb);
	}

	/* Zap previous list */
	while (wmh_FIRST_CLIP_TYPE(ctxt)) {
		struct wmh_clipboard_type *type;
		type = wmh_FIRST_CLIP_TYPE(ctxt);
		wmh_DEL_CLIP_TYPE(ctxt, type);
		free(type->mime_type);
		free(type);
	}

	free(wmh_priv);

	return GGI_OK;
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
