/* $Id: move.c,v 1.3 1999/06/08 00:41:10 marcus Exp $
******************************************************************************

   Graphics library for GGI. WMH stuff.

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

#include "xwmh.h"


int GGIwmh_x_move(ggi_visual *vis,int x,int y)
{
	ggi_xwin_common *priv;                                                   
	priv=LIBGGI_PRIVATE(vis);

	ggLock(priv->x.xliblock);                                        
	XMoveWindow(priv->x.display, priv->window, x, y);
        XSync(priv->x.display,0);
	ggUnlock(priv->x.xliblock);

	return 0;
}

int GGIwmh_x_resize(ggi_visual *vis,int x,int y)
{
	ggi_xwin_common *priv;                                                   
	priv=LIBGGI_PRIVATE(vis);

	ggLock(priv->x.xliblock);                                        
	XResizeWindow(priv->x.display, priv->window, x, y);
        XSync(priv->x.display,0);
	ggUnlock(priv->x.xliblock);

	return 0;
}

int GGIwmh_x_allowresize(ggi_visual *vis, int xmin, int ymin,
			 int xmax, int ymax, int xstep, int ystep)
{
	XSizeHints hints;
	ggi_xwin_common *priv;                                                   
	priv=LIBGGI_PRIVATE(vis);

	if (xmin<1  || ymin<1  || xstep<1 || ystep<1 || 
	    xmin>xmax || ymin>ymax ) return -1;

	ggLock(priv->x.xliblock);

	hints.flags=PMinSize|PMaxSize|PResizeInc;

	hints.min_width =xmin;
	hints.min_height=ymin;
	hints.max_width =xmax;
	hints.max_height=ymax;
	hints.width_inc =xstep;
	hints.height_inc=ystep;

	XSetWMNormalHints(priv->x.display, priv->window, &hints);
        XSync(priv->x.display,0);

	ggUnlock(priv->x.xliblock);

	return 0;
}

int GGIwmh_x_maximize(ggi_visual *vis,int x,int y)
{
	ggi_xwin_common *priv;
	Window w_dummy;
	int i_dummy;
	unsigned int ui_dummy,width,height;
	
	priv=LIBGGI_PRIVATE(vis);

	ggLock(priv->x.xliblock);                                        

	XGetGeometry(priv->x.display, RootWindow(priv->x.display, priv->x.screen), 
		&w_dummy, &i_dummy, &i_dummy,
		&width,&height,
		&ui_dummy,&ui_dummy);
	XResizeWindow(priv->x.display, priv->window, x*width/100, y*height/100);
        XSync(priv->x.display,0);
	ggUnlock(priv->x.xliblock);

	return 0;
}

int GGIwmh_x_moveicon(ggi_visual *vis,int x,int y)
{
	return -1;
}
