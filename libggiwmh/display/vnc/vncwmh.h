/* $Id: vncwmh.h,v 1.2 2008/02/11 22:27:54 pekberg Exp $
******************************************************************************

   WMH extension - pseudo_stubs target header

   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]
   Copyright (C) 2008 Peter Rosin	[peda@lysator.liu.se]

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

#ifndef _GGI_DISPLAY_VNC_WMH_H
#define _GGI_DISPLAY_VNC_WMH_H

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/vnc.h>
#include <ggi/internal/wmh.h>

/*
wmhfunc_move		WMH_vnc_move;
wmhfunc_resize		WMH_vnc_resize;
wmhfunc_getpos		WMH_vnc_getpos;
wmhfunc_getsize		WMH_vnc_getsize;
*/
wmhfunc_settitle	WMH_vnc_settitle;
/*
wmhfunc_maximize		WMH_vnc_maximize;
wmhfunc_zorder		WMH_vnc_zorder;
wmhfunc_iconify		WMH_vnc_iconify;
wmhfunc_moveicon		WMH_vnc_moveicon;
wmhfunc_seticontitle	WMH_vnc_seticontitle;
wmhfunc_allowresize	WMH_vnc_allowresize;
*/
wmhfunc_setflags	WMH_vnc_setflags;
wmhfunc_clipopen	WMH_vnc_clipopen;
wmhfunc_clipclose	WMH_vnc_clipclose;
wmhfunc_clipadd		WMH_vnc_clipadd;
wmhfunc_clipaddcb	WMH_vnc_clipaddcb;
wmhfunc_clipget		WMH_vnc_clipget;

GG_TAILQ_HEAD(wmh_vnc_clips, wmh_vnc_clip);

struct wmh_vnc_clip {
	char *mime_type;
	uint8_t *data;
	size_t size;
	ggiwmh_clipboard_callback *callback;
	void *user;
	GG_TAILQ_ENTRY(wmh_vnc_clip) list;
};

#define INIT_CLIPS(vncpriv)   GG_TAILQ_INIT(&(vncpriv)->clips)
#define FIRST_CLIP(vncpriv)   GG_TAILQ_FIRST(&(vncpriv)->clips)
#define NEXT_CLIP(vncpriv,v)  GG_TAILQ_NEXT((v), list)
#define ADD_CLIP(vncpriv,v) \
                GG_TAILQ_INSERT_TAIL(&(vncpriv)->clips, (v), list)
#define DEL_CLIP(vncpriv,v) \
                GG_TAILQ_REMOVE(&(vncpriv)->clips, (v), list)
#define FOREACH_CLIP(v,vncpriv) \
                GG_TAILQ_FOREACH((v), &(vncpriv)->clips, list)

struct wmh_vnc_priv {
	uint32_t opened;
	struct gg_observer *observer;
	struct wmh_vnc_clips clips;
	int emu_utf8;
};

#endif /* _GGI_DISPLAY_VNC_WMH_H */
