/* $Id: size.c,v 1.11 2008/01/03 20:25:59 cegger Exp $
******************************************************************************

   Graphics library for GGIWmh. Position and Size.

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

#include "config.h"
#include "quartzwmh.h"
#include <ggi/input/quartz.h>
#include <ggi/internal/wmh_debug.h>


int _WMH_quartz_numberForKey(CFDictionaryRef desc, CFStringRef key)
{
	CFNumberRef value;
	int num = 0;

	value = CFDictionaryGetValue(desc, key);
	if (value == NULL)
		return 0;

	CFNumberGetValue(value, kCFNumberIntType, &num);
	return num;
}


static OSStatus _ggiwmh_getgeometry(struct wmh_context *ctxt, Rect *bounds)
{
	ggi_quartz_priv *priv;

	priv = QUARTZ_PRIV(ctxt->vis);

	/* kWindowContentRgn gets bounds w/o and,
	 * kWindowStructureRgn gets bounds with window decoration
	 */
	if (ctxt->flags & GGIWMHFLAG_WITHDECORATION) {
		return GetWindowBounds(priv->theWindow,
					kWindowStructureRgn, bounds);
	} else {
		return GetWindowBounds(priv->theWindow,
					kWindowContentRgn, bounds);
	}
}

int WMH_quartz_getpos(struct wmh_context *ctxt, int *x,int *y)
{
	int err;
	Rect bounds;

	err = _ggiwmh_getgeometry(ctxt, &bounds);
	LIB_ASSERT(err == noErr, "Could not figure window position\n");

	*x = bounds.left;
	*y = bounds.top;

	return GGI_OK;
}

int WMH_quartz_getsize(struct wmh_context *ctxt, int *x,int *y)
{
	int err;
	Rect bounds;

	err = _ggiwmh_getgeometry(ctxt, &bounds);
	LIB_ASSERT(err == noErr, "Could not figure window size\n");

	*x = bounds.right - bounds.left;
	*y = bounds.bottom - bounds.top;

	return GGI_OK;
}

int WMH_quartz_resize(struct wmh_context *ctxt, int x,int y)
{
	ggi_quartz_priv *priv;
	priv = QUARTZ_PRIV(ctxt->vis);

	LIB_ASSERT(priv != NULL, "priv == NULL\n");

	if (priv->fullscreen)
		return GGI_ENOMATCH;

	if (ctxt->flags & GGIWMHFLAG_WITHDECORATION) {
		Rect structureWidth;

		GetWindowStructureWidths(priv->theWindow, &structureWidth);

		/* structureWidth now contains the width of the structure
		 * region on each edge of priv->theWindow
		 */
		x -= (structureWidth.left + structureWidth.right);
		y -= (structureWidth.bottom + structureWidth.top);
		if (x < 0 || y < 0) {
			return GGI_ENOSPACE;
		}
	}


	SizeWindow(priv->theWindow, x, y, 1);
//	if (!priv->enableUserResize && priv->inp) {
	if (priv->inp) {
		struct gii_cmddata_resize resize;

		resize.window = priv->theWindow;
		resize.curRect.left = 0;
		resize.curRect.top = 0;
		resize.curRect.right = x;
		resize.curRect.bottom = y;

		ggBroadcast(priv->inp->channel,
			GII_CMDCODE_RESIZE, &resize);
	}
	return GGI_OK;
}

int WMH_quartz_allowresize(struct wmh_context *ctxt, int xmin, int ymin,
			int xmax, int ymax, int xstep, int ystep)
{
	WindowAttributes winAttrs;
	ggi_quartz_priv *priv;
	HISize min, max;

	priv = QUARTZ_PRIV(ctxt->vis);

	LIB_ASSERT(priv != NULL, "priv == NULL\n");

	if (priv->fullscreen)
		return GGI_ENOMATCH;

	if ((xmin < 0)  || (ymin < 0)
	   || (xstep < 1) || (ystep < 1)
	   || (xmin > xmax) || (ymin > ymax) )
	{
		return GGI_ENOSPACE;
	}

	if (ctxt->flags & GGIWMHFLAG_WITHDECORATION) {
		Rect structureWidth;

		GetWindowStructureWidths(priv->theWindow, &structureWidth);

		/* structureWidth now contains the width of the structure
		 * region on each edge of priv->theWindow
		 */
		xmin -= (structureWidth.left + structureWidth.right);
		ymin -= (structureWidth.bottom + structureWidth.top);
		xmax -= (structureWidth.left + structureWidth.right);
		ymax -= (structureWidth.bottom + structureWidth.top);
		if (xmin < 0 || ymin < 0) {
			return GGI_ENOSPACE;
		}
	}


	winAttrs = kWindowLiveResizeAttribute | kWindowResizableAttribute;

	priv->windowAttrs |= winAttrs;

	ChangeWindowAttributes(priv->theWindow, winAttrs,
				kWindowNoAttributes);

	min.width = xmin;
	min.height = ymin;
	max.width = xmax;
	max.height = ymax;

	HISizeConvert(&min, kHICoordSpaceScreenPixel, priv->theWindow,
		kHICoordSpace72DPIGlobal, priv->theWindow);
	HISizeConvert(&max, kHICoordSpaceScreenPixel, priv->theWindow,
		kHICoordSpace72DPIGlobal, priv->theWindow);

	SetWindowResizeLimits(priv->theWindow, &min, &max);

#if 0
	priv->enableUserResize = 1;
#endif
	return GGI_OK;
}

int WMH_quartz_maximize(struct wmh_context *ctxt, int x,int y)
{
	ggi_quartz_priv *priv;
	int width, height;

	priv = QUARTZ_PRIV(ctxt->vis);

	LIB_ASSERT(priv != NULL, "priv == NULL\n");

	if (priv->fullscreen)
		return GGI_ENOMATCH;

	width = _wmh_screenwidth(priv->cur_mode) * x / 100;
	height = _wmh_screenheight(priv->cur_mode) * y / 100;

	fprintf(stderr, "x %i%%, y %i%%, width %i, height %i\n",
		x,y, width, height);

	return WMH_quartz_resize(ctxt, width, height);
}
