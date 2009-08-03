/* $Id: init.c,v 1.33 2009/08/03 16:04:34 pekberg Exp $
******************************************************************************

   Graphics library for GGI.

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
#include "xwmh.h"
#include <string.h>
#include <ggi/gii-module.h>
#include <ggi/internal/wmh_debug.h>

static struct wmh_ops wmh_x_ops = {
	WMH_x_move,
	WMH_x_resize,
	WMH_x_getpos,
	WMH_x_getsize,
	WMH_x_settitle,
	WMH_x_maximize,
	WMH_x_zorder,
	WMH_x_iconify,
	WMH_x_moveicon,
	WMH_x_seticontitle,
	WMH_x_allowresize,
	WMH_x_setflags,
	WMH_x_clipopen,
	WMH_x_clipclose,
	WMH_x_clipadd,
	WMH_x_clipaddcb,
	WMH_x_clipget
};

static int WMH_x_listener(void *arg, uint32_t flag, void *data)
{
	struct wmh_context *ctxt = arg;
	ggi_x_priv *xpriv = GGIX_PRIV(ctxt->vis);

	switch(flag) {
	case GII_CMDCODE_CLOSE:
		{
			gii_event giiev;

			giiev.any.size = sizeof(gii_fromapi_nodata_event);
			giiev.any.type = evFromAPI;
			giiev.fromapi.api_id = libggiwmh->id;
			giiev.fromapi.code   = GII_SLI_CODE_WMH_CLOSEREQUEST;
			ggControl(xpriv->inp->channel,GII_CMDCODE_INJECT_EVENT,&giiev);
		}
		break;
	case GII_CMDCODE_FOCUS:
		{
			gii_event giiev;
			struct gii_sli_data_focus focusdata;
			struct gii_xwin_cmddata_focus *inboundfocusdata=data;

			focusdata.has_focus=inboundfocusdata->has_focus;
			giiev.any.size = sizeof(gii_fromapi_nodata_event)
						+ sizeof(focusdata);
			giiev.any.type = evFromAPI;
			giiev.fromapi.api_id = libggiwmh->id;
			giiev.fromapi.code   = GII_SLI_CODE_WMH_FOCUS;
			memcpy(giiev.fromapi.data, &focusdata,
				sizeof(focusdata));
			ggControl(xpriv->inp->channel,
				GII_CMDCODE_INJECT_EVENT, &giiev);
		}
		break;
	case GII_CMDCODE_SELECTION_REQUEST:
		{
			struct gii_xwin_cmddata_selection *selection = data;
			WMH_x_cliprender(ctxt, selection);
		}
		break;
	case GII_CMDCODE_SELECTION_CLEAR:
		{
			struct gii_xwin_cmddata_selection *selection = data;
			WMH_x_clipclear(ctxt, selection);
		}
		break;
	}
	return 0;
}


static int
WMH_x_exit(struct wmh_context *ctxt)
{
	struct ggiwmh_x_priv *priv = ctxt->priv;

	DPRINT_LIBS("GGIclose(%p) called\n", ctxt);

	if (!priv)
		return GGI_OK;

	DPRINT("unregister listener %p\n", priv->observ);
	ggDelObserver(priv->observ);

	while (FIRST_CLIP(&priv->clipboard)) {
		struct WMH_x_clip *clip;
		clip = FIRST_CLIP(&priv->clipboard);
		DEL_HEAD_CLIP(&priv->clipboard);
		free(clip->mime_type);
		free(clip->data);
		free(clip);
	}

	while (FIRST_CLIP(&priv->primary)) {
		struct WMH_x_clip *clip;
		clip = FIRST_CLIP(&priv->primary);
		DEL_HEAD_CLIP(&priv->primary);
		free(clip->mime_type);
		free(clip->data);
		free(clip);
	}

	free(priv);
	ctxt->priv = NULL;

	return GGI_OK;
}


static int
WMH_x_init(struct wmh_context *ctxt,
	   const char *tgt,
	   const char *args,
	   void *argptr)
{
	
	ggi_x_priv *xpriv = GGIX_PRIV(ctxt->vis);
	struct ggiwmh_x_priv *ggiwmh_xpriv = NULL;

	/* Cannot use WMH on an X window which is in the root window. */
	if (xpriv->parentwin == 
	    RootWindow(xpriv->disp, xpriv->vilist[xpriv->viidx].vi->screen))
	{
		return GGI_ENOFUNC;
	}

	ctxt->ops = &wmh_x_ops;

	LIB_ASSERT(ctxt->priv == NULL, "GGIopen() called the second time?\n");

	ggiwmh_xpriv = calloc(1, sizeof(struct ggiwmh_x_priv));
	if (ggiwmh_xpriv == NULL) {
		return GGI_ENOMEM;
	}
	INIT_CLIPS(&ggiwmh_xpriv->clipboard);
	INIT_CLIPS(&ggiwmh_xpriv->primary);
	ctxt->priv = ggiwmh_xpriv;

	if (xpriv->inp != NULL) {
		ggiwmh_xpriv->observ = ggObserve(xpriv->inp->channel,
			WMH_x_listener, ctxt);
	}
	
#if 0
	Atom wm_delete = XInternAtom( xpriv->disp, "WM_DELETE_WINDOW", 1 );
	XSetWMProtocols( xpriv->disp, xpriv->parentwin, &wm_delete, 1 );
#endif
	ggiwmh_xpriv->xa_ggiwmh =
		XInternAtom(xpriv->disp, "GGIWMH", False);
	ggiwmh_xpriv->xa_ggiwmh_primary =
		XInternAtom(xpriv->disp, "GGIWMH_PRIMARY", False);
	ggiwmh_xpriv->xa_ggiwmh_clip =
		XInternAtom(xpriv->disp, "GGIWMH_CLIP", False);
	ggiwmh_xpriv->xa_clipboard =
		XInternAtom(xpriv->disp, "CLIPBOARD", False);
	ggiwmh_xpriv->xa_targets =
		XInternAtom(xpriv->disp, "TARGETS", False);
	ggiwmh_xpriv->xa_multiple =
		XInternAtom(xpriv->disp, "MULTIPLE", False);
	ggiwmh_xpriv->xa_atom_pair =
		XInternAtom(xpriv->disp, "ATOM_PAIR", False);
	ggiwmh_xpriv->xa_utf8_string =
		XInternAtom(xpriv->disp, "UTF8_STRING", False);
	ggiwmh_xpriv->xa_text =
		XInternAtom(xpriv->disp, "TEXT", False);
	
	/* window coords don't include window deco */
	ctxt->flags = 0x0;
	
	return 0;
}

struct wmh_module_context WMH_x = {
	GG_MODULE_INIT("display-x-wmh", 0, 1, WMH_MODULE_CONTEXT),
	WMH_x_init,
	WMH_x_exit
};

static struct wmh_module_context *_WMHdl_x[] = {
	&WMH_x,
	NULL
};

EXPORTFUNC
int WMHdl_x(int item, void **itemptr);
int WMHdl_x(int item, void **itemptr) {
	struct wmh_module_context ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct wmh_module_context ***)itemptr;
		*modulesptr = _WMHdl_x;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
