/* $Id: init.c,v 1.10 2007/03/07 23:23:20 pekberg Exp $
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
#include <windows.h>

EXPORTFUNC int
WMHdl_directx_wmh(struct wmh_module *wmh_mod,
	const char *tgt, const char *args, void *argptr);

int
WMHdl_directx_wmh(struct wmh_module *wmh_mod,
	const char *tgt, const char *args, void *argptr)
{
	struct gg_stem *stem = wmh_mod->instance.stem;
	struct ggi_visual *vis = GGI_VISUAL(stem);
	wmhpriv *priv = LIBGGI_WMHEXT(vis);
	directx_priv *dxpriv = LIBGGI_PRIVATE(vis);

	/* Cannot use WMH on a window which is in the root window. */
	if (dxpriv->hParent == GetDesktopWindow())
	    return GGI_ENOMATCH;

	priv->move     = GGIwmh_directx_move;
	priv->resize   = GGIwmh_directx_resize;
	priv->getpos   = GGIwmh_directx_getpos;
	priv->getsize  = GGIwmh_directx_getsize;
	priv->settitle = GGIwmh_directx_settitle;
	priv->maximize = GGIwmh_directx_maximize;
	priv->zorder   = GGIwmh_directx_zorder;
	priv->iconify  = GGIwmh_directx_iconify;
	priv->moveicon = GGIwmh_directx_moveicon;
	priv->seticontitle = GGIwmh_directx_seticontitle;
	priv->allowresize  = GGIwmh_directx_allowresize;
	priv->setflags = GGIwmh_directx_setflags;

	/* window coords don't include window deco */
	LIBGGIWMH_FLAGS(vis) = 0x0;
	return 0;
}
