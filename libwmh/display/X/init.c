/* $Id: init.c,v 1.3 1999/03/21 23:02:36 marcus Exp $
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

#include "xwmh.h"


int GGIdlinit(ggi_visual *vis, const char *args, void *argptr)
{
	ggiwmhext *priv = LIBGGI_WMHEXT(vis);

	priv->move     = GGIwmh_x_move;
	priv->resize   = GGIwmh_x_resize;
	priv->settitle = GGIwmh_x_settitle;
	priv->maximize = GGIwmh_x_maximize;
	priv->zorder   = GGIwmh_x_zorder;
	priv->iconify  = GGIwmh_x_iconify;
	priv->moveicon = GGIwmh_x_moveicon;
	priv->seticontitle = GGIwmh_x_seticontitle;
	
	return GGI_DL_EXTENSION;
}

int GGIdlcleanup(ggi_visual *vis)
{
	return 0;
}

#include <ggi/internal/ggidlinit.h>
