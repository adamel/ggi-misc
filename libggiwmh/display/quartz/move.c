/* $Id: move.c,v 1.1 2004/12/30 16:04:52 cegger Exp $
******************************************************************************

   Graphics library for GGI. WMH stuff.

   Copyright (C) 2004 Peter Ekberg	[peda@lysator.liu.se]
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]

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

#include "quartzwmh.h"
#include <ggi/internal/wmh_debug.h>


int GGIwmh_quartz_move(ggi_visual *vis,int x,int y)
{
	ggi_quartz_priv *priv;                                                   
	priv = QUARTZ_PRIV(vis);

	if (priv->fullscreen)
		return GGI_ENOMATCH;

	/* Use MoveWindowStructure later here to
	 * move the window with x,y include
	 * the window decoration */
	MoveWindow(priv->theWindow, x, y, FALSE);

	return GGI_OK;
}

static OSStatus _ggiwmh_getgeometry(ggi_visual *vis, Rect *bounds)
{
	ggi_quartz_priv *priv;

	priv = QUARTZ_PRIV(vis);

	/* kWindowContentRgn gets bounds w/o and,
	 * kWindowStructureRgn gets bounds with window decoration
	 */
	return GetWindowBounds(priv->theWindow, kWindowContentRgn, bounds);
}

int GGIwmh_quartz_getpos(ggi_visual *vis,int *x,int *y)
{
	int err;
	Rect bounds;

	err = _ggiwmh_getgeometry(vis, &bounds);
	LIB_ASSERT(err == noErr, "Could not figure window position\n");

	*x = bounds.left;
	*y = bounds.top;

	return GGI_OK;
}

int GGIwmh_quartz_getsize(ggi_visual *vis,int *x,int *y)
{
	int err;
	Rect bounds;

	err = _ggiwmh_getgeometry(vis, &bounds);
	LIB_ASSERT(err == noErr, "Could not figure window size\n");

	*x = bounds.right - bounds.left;
	*y = bounds.bottom - bounds.top;

	return GGI_OK;
}

int GGIwmh_quartz_resize(ggi_visual *vis,int x,int y)
{
	ggi_quartz_priv *priv;
	priv = QUARTZ_PRIV(vis);

	if (priv->fullscreen)
		return GGI_ENOMATCH;

	SizeWindow(priv->theWindow, x, y, 1);
	GGI_quartz_updateWindowContext(vis);

	return GGI_OK;
}

int GGIwmh_quartz_allowresize(ggi_visual *vis, int xmin, int ymin,
			 int xmax, int ymax, int xstep, int ystep)
{
	ggi_quartz_priv *priv;
	priv = QUARTZ_PRIV(vis);

	if (priv->fullscreen)
		return GGI_ENOMATCH;

	if ((xmin < 0)  || (ymin < 0)
	   || (xstep < 1) || (ystep < 1)
	   || (xmin > xmax) || (ymin > ymax) )
	{
		return GGI_ENOSPACE;
	}


	return GGI_ENOFUNC;
}

int GGIwmh_quartz_maximize(ggi_visual *vis,int x,int y)
{
	return GGI_ENOFUNC;
}

int GGIwmh_quartz_moveicon(ggi_visual *vis,int x,int y)
{
	return GGI_ENOFUNC;
}
