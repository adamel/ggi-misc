/* $Id: init.c,v 1.15 2007/03/05 19:35:39 cegger Exp $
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


static int
GGIclose(struct wmh_module *wmh_mod)
{
	struct gg_stem *stem = wmh_mod->module.stem;
	struct ggi_visual *vis = GGI_VISUAL(stem);
	wmhpriv *priv = LIBGGI_WMHEXT(vis);
	struct ggiwmh_quartz_priv *ggiwmh_qzpriv;

	DPRINT_LIBS("GGIclose(%p, %p) called\n", vis, dlh);

	/* This function is called twice */
	if (priv != NULL && priv->priv != NULL) {
		ggiwmh_qzpriv = priv->priv;
		DPRINT("unregister listener %p\n", ggiwmh_qzpriv->observ);
		ggDelObserver(ggiwmh_qzpriv->observ);
		free(priv->priv);
		priv->priv = NULL;
	}

	return GGI_OK;
}

EXPORTFUNC int
WMHdl_quartz_wmh(struct wmh_module *wmh_mod,
	const char *tgt, const char *args, void *argptr);

int
WMHdl_quartz_wmh(struct wmh_module *wmh_mod,
	const char *tgt, const char *args, void *argptr)
{
	struct gg_stem *stem = wmh_mod->module.stem;
	struct ggi_visual *vis = GGI_VISUAL(stem);
	wmhpriv *priv = LIBGGI_WMHEXT(vis);
	ggi_quartz_priv *ggi_qzpriv = QUARTZ_PRIV(vis);
	struct ggiwmh_quartz_priv *ggiwmh_qzpriv = NULL;

	DPRINT_LIBS("GGIopen(%p, %p, \"%s\", %p) called\n",
		vis, dlh, args, argptr);

	priv->move     = GGIwmh_quartz_move;
	priv->resize   = GGIwmh_quartz_resize;
	priv->getpos   = GGIwmh_quartz_getpos;
	priv->getsize  = GGIwmh_quartz_getsize;
	priv->settitle = GGIwmh_quartz_settitle;
	priv->maximize = GGIwmh_quartz_maximize;
	priv->zorder   = GGIwmh_quartz_zorder;
	priv->iconify  = GGIwmh_quartz_iconify;
	priv->moveicon = GGIwmh_quartz_moveicon;
	priv->seticontitle = GGIwmh_quartz_seticontitle;
	priv->allowresize  = GGIwmh_quartz_allowresize;
	priv->setflags = GGIwmh_quartz_setflags;

	LIB_ASSERT(priv->priv == NULL, "GGIopen() called the second time?\n");

	ggiwmh_qzpriv = calloc(1, sizeof(struct ggiwmh_quartz_priv));
	if (ggiwmh_qzpriv == NULL) {
		return GGI_ENOMEM;
	}
	priv->priv = ggiwmh_qzpriv;

	/* window coords don't include window deco by default */
	LIBGGIWMH_FLAGS(vis) = 0x0;

	if (ggi_qzpriv->inp != NULL) {
		ggiwmh_qzpriv->observ = ggObserve(ggi_qzpriv->inp->channel,
			GGIWMH_quartz_listener, vis);
	}

	wmh_mod->ops.close = GGIclose;
	return 0;
}
