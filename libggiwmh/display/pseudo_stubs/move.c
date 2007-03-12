/* $Id: move.c,v 1.3 2007/02/23 19:07:46 cegger Exp $
******************************************************************************

   Graphics library for GGI. WMH stuff.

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

#include "config.h"
#include "pseudostubswmh.h"

int WMH_pseudo_stubs_move(struct wmh_window *wmh,int x,int y)
{
	struct pseudo_priv *priv = wmh->priv;

	return ggiWmhMove(priv->parent_stem, x, y);
}

int WMH_pseudo_stubs_getpos(struct wmh_window *wmh,int *x,int *y)
{
	struct pseudo_priv *priv = wmh->priv;

	return ggiWmhGetPos(priv->parent_stem, x, y);
}

int WMH_pseudo_stubs_getsize(struct wmh_window *wmh,int *x,int *y)
{
	struct pseudo_priv *priv = wmh->priv;

	return ggiWmhGetSize(priv->parent_stem, x, y);
}

int WMH_pseudo_stubs_resize(struct wmh_window *wmh,int x,int y)
{
	struct pseudo_priv *priv = wmh->priv;

	return ggiWmhResize(priv->parent_stem, x, y);
}

int WMH_pseudo_stubs_allowresize(struct wmh_window *wmh, int xmin, int ymin,
			 int xmax, int ymax, int xstep, int ystep)
{
	struct pseudo_priv *priv = wmh->priv;

	return ggiWmhAllowResize(priv->parent_stem,
			xmin, ymin, xmax, ymax, xstep, ystep);
}

int WMH_pseudo_stubs_maximize(struct wmh_window *wmh,int x,int y)
{
	struct pseudo_priv *priv = wmh->priv;

	return ggiWmhMaximize(priv->parent_stem, x, y);
}

int WMH_pseudo_stubs_moveicon(struct wmh_window *wmh,int x,int y)
{
	struct pseudo_priv *priv = wmh->priv;

	return ggiWmhMoveIcon(priv->parent_stem, x, y);
}
