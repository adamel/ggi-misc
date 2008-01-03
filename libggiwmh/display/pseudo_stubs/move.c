/* $Id: move.c,v 1.5 2007/08/14 11:14:12 pekberg Exp $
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

int WMH_pseudo_stubs_move(struct wmh_context *ctxt,int x,int y)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhMove(priv->parent, x, y);
}

int WMH_pseudo_stubs_getpos(struct wmh_context *ctxt,int *x,int *y)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhGetPos(priv->parent, x, y);
}

int WMH_pseudo_stubs_getsize(struct wmh_context *ctxt,int *x,int *y)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhGetSize(priv->parent, x, y);
}

int WMH_pseudo_stubs_resize(struct wmh_context *ctxt,int x,int y)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhResize(priv->parent, x, y);
}

int WMH_pseudo_stubs_allowresize(struct wmh_context *ctxt, int xmin, int ymin,
			 int xmax, int ymax, int xstep, int ystep)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhAllowResize(priv->parent,
			xmin, ymin, xmax, ymax, xstep, ystep);
}

int WMH_pseudo_stubs_maximize(struct wmh_context *ctxt,int x,int y)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhMaximize(priv->parent, x, y);
}

int WMH_pseudo_stubs_moveicon(struct wmh_context *ctxt,int x,int y)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhMoveIcon(priv->parent, x, y);
}
