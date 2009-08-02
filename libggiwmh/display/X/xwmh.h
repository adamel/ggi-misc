/* $Id: xwmh.h,v 1.10 2009/07/31 12:51:31 pekberg Exp $
******************************************************************************

   WMH extension - X target header

   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]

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

#ifndef _GGI_DISPLAY_XWMH_H
#define _GGI_DISPLAY_XWMH_H

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/x.h>
#include <ggi/internal/wmh.h>


wmhfunc_move		WMH_x_move;
wmhfunc_resize		WMH_x_resize;
wmhfunc_getpos		WMH_x_getpos;
wmhfunc_getsize		WMH_x_getsize;
wmhfunc_settitle	WMH_x_settitle;
wmhfunc_maximize	WMH_x_maximize;
wmhfunc_zorder		WMH_x_zorder;
wmhfunc_iconify		WMH_x_iconify;
wmhfunc_moveicon	WMH_x_moveicon;
wmhfunc_seticontitle	WMH_x_seticontitle;
wmhfunc_allowresize	WMH_x_allowresize;
wmhfunc_setflags	WMH_x_setflags;
wmhfunc_clipopen	WMH_x_clipopen;
wmhfunc_clipclose	WMH_x_clipclose;
wmhfunc_clipadd		WMH_x_clipadd;
wmhfunc_clipaddcb	WMH_x_clipaddcb;
wmhfunc_clipget		WMH_x_clipget;

/* stored clips and callbacks for delayed clipboard rendering */

GG_SIMPLEQ_HEAD(WMH_x_clips, WMH_x_clip);

struct WMH_x_clip {
	Atom target;
	char *mime_type;
	uint8_t *data;
	size_t size;
	ggiwmh_clipboard_callback *callback;
	void *user;
	GG_SIMPLEQ_ENTRY(WMH_x_clip) list;
};

#define INIT_CLIPS(xpriv)   GG_SIMPLEQ_INIT(&(xpriv)->clips)
#define FIRST_CLIP(xpriv)   GG_SIMPLEQ_FIRST(&(xpriv)->clips)
#define NEXT_CLIP(xpriv,v)  GG_SIMPLEQ_NEXT((v), list)
#define ADD_CLIP(xpriv,v) \
                GG_SIMPLEQ_INSERT_TAIL(&(xpriv)->clips, (v), list)
#define DEL_HEAD_CLIP(xpriv) \
                GG_SIMPLEQ_REMOVE_HEAD(&(xpriv)->clips, list)
#define FOREACH_CLIP(v,xpriv) \
                GG_SIMPLEQ_FOREACH((v), &(xpriv)->clips, list)

struct ggiwmh_x_priv {
	uint32_t opened;
	Time acquire_time;
	struct gg_observer *observ;
	struct WMH_x_clips clips;
	Time time;
	int targets;
};

int WMH_x_cliprender(struct wmh_context *ctxt,
	struct gii_xwin_cmddata_selection *selection);
int WMH_x_clipclear(struct wmh_context *ctxt,
	struct gii_xwin_cmddata_selection *selection);

#endif /* _GGI_DISPLAY_XWMH_H */
