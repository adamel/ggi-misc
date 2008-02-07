/* $Id: stubs.c,v 1.13 2008/01/04 17:22:19 cegger Exp $
******************************************************************************

   Wmh extension stubs.

   Copyright (C) 1999 Andreas Beck - becka@ggi-project.org
  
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

#include <stdio.h>

#include "config.h"
#include <ggi/internal/wmh.h>

/* Move the current window to position x,y on the root window.
 */
int ggiWmhMove(ggi_visual_t vis,int x,int y)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhMove(ctxt, x, y);
}

/* Get the current position of the window on the root window
 */
int ggiWmhGetPos(ggi_visual_t vis,int *x,int *y)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhGetPos(ctxt, x, y);
}

/* Resize the window. Note, that this _does_not_ resize the visual.
 */
int ggiWmhResize(ggi_visual_t vis,int x,int y)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhResize(ctxt, x, y);
}

/* Get the current window size as given by the window system.
 */
int ggiWmhGetSize(ggi_visual_t vis,int *x,int *y)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhGetSize(ctxt, x, y);
}

/* Set the window title.
 */
int ggiWmhSetTitle(ggi_visual_t vis,const char *title)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhSetTitle(ctxt, title);
}

/* Moving/Resizing the window
 */
int ggiWmhMaximize(ggi_visual_t vis,int xperc,int yperc)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);

	if (xperc < 0 || xperc > 100)
		return GGI_EARGINVAL;
	if (yperc < 0 || yperc > 100)
		return GGI_EARGINVAL;

	return _ggiWmhMaximize(ctxt, xperc, yperc);
}

/* Move the window in the window stack
 */
int ggiWmhZOrder(ggi_visual_t vis, uint32_t command)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhZOrder(ctxt, command);
}

/* Icon stuff.
 */
int ggiWmhIconify(ggi_visual_t vis, int icon)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhIconify(ctxt, icon);
}

int ggiWmhMoveIcon(ggi_visual_t vis,int x,int y)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhMoveIcon(ctxt, x, y);
}

int ggiWmhSetIconTitle(ggi_visual_t vis, const char *title)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhSetIconTitle(ctxt, title);
}

int ggiWmhAllowResize(ggi_visual_t vis,
			int xmin, int ymin, int xmax, int ymax,
			int xstep, int ystep)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhAllowResize(ctxt, xmin, ymin, xmax, ymax, xstep, ystep);
}



/* flags */

int ggiWmhSetFlags(ggi_visual_t vis, uint32_t flags)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhSetFlags(ctxt, flags);
}

uint32_t ggiWmhGetFlags(ggi_visual_t vis)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return ctxt->flags;
}


/* Clipboard */

int
ggiWmhClipboardOpen(ggi_visual_t vis, uint32_t flags)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhClipboardOpen(ctxt, flags);
}

int
ggiWmhClipboardClose(ggi_visual_t vis)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhClipboardClose(ctxt);
}

int
ggiWmhClipboardAdd(ggi_visual_t vis,
	const char *mime_type, const void *data, size_t size)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhClipboardAdd(ctxt, mime_type, data, size);
}

int
ggiWmhClipboardAddCB(ggi_visual_t vis,
	const char *mime_type,
	ggiwmh_clipboard_callback *callback, void *user)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhClipboardAddCB(ctxt, mime_type, callback, user);
}

int
ggiWmhClipboardGet(ggi_visual_t vis,
	const char *mime_type, void *data, size_t *size)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);
	return _ggiWmhClipboardGet(ctxt, mime_type, data, size);
}
