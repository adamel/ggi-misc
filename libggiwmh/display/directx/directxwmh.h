/* $Id: directxwmh.h,v 1.5 2008/02/07 11:41:45 pekberg Exp $
******************************************************************************

   WMH extension - directx target header

   Copyright (C) 2004 Peter Ekberg	[peda@lysator.liu.se]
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

#ifndef _GGI_DISPLAY_DIRECTXWMH_H
#define _GGI_DISPLAY_DIRECTXWMH_H

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/directx.h>
#include <ggi/internal/wmh.h>


wmhfunc_move		GGIwmh_directx_move;
wmhfunc_resize		GGIwmh_directx_resize;
wmhfunc_getpos		GGIwmh_directx_getpos;
wmhfunc_getsize		GGIwmh_directx_getsize;
wmhfunc_settitle	GGIwmh_directx_settitle;
wmhfunc_maximize	GGIwmh_directx_maximize;
wmhfunc_zorder		GGIwmh_directx_zorder;
wmhfunc_iconify		GGIwmh_directx_iconify;
wmhfunc_moveicon	GGIwmh_directx_moveicon;
wmhfunc_seticontitle	GGIwmh_directx_seticontitle;
wmhfunc_allowresize	GGIwmh_directx_allowresize;
wmhfunc_setflags	GGIwmh_directx_setflags;
wmhfunc_clipopen	GGIwmh_directx_clipopen;
wmhfunc_clipclose	GGIwmh_directx_clipclose;
wmhfunc_clipadd		GGIwmh_directx_clipadd;
wmhfunc_clipaddcb	GGIwmh_directx_clipaddcb;
wmhfunc_clipget		GGIwmh_directx_clipget;

/* registered clipboard formats */

GG_SLIST_HEAD(wmh_dx_clipboard_types, wmh_dx_clipboard_type);

struct wmh_dx_clipboard_type {
	char *mime_type;
	UINT format;
	GG_SLIST_ENTRY(wmh_dx_clipboard_type) list;
};

#define INIT_REG_CLIP_TYPES(dxpriv)   GG_SLIST_INIT(&(dxpriv)->clip_types)
#define FIRST_REG_CLIP_TYPE(dxpriv)   GG_SLIST_FIRST(&(dxpriv)->clip_types)
#define NEXT_REG_CLIP_TYPE(dxpriv,v)  GG_SLIST_NEXT((v), list)
#define ADD_REG_CLIP_TYPE(dxpriv,v) \
                GG_SLIST_INSERT_HEAD(&(dxpriv)->clip_types, (v), list)
#define DEL_HEAD_REG_CLIP_TYPE(dxpriv) \
                GG_SLIST_REMOVE_HEAD(&(dxpriv)->clip_types, list)
#define FOREACH_REG_CLIP_TYPE(v,dxpriv) \
                GG_SLIST_FOREACH((v), &(dxpriv)->clip_types, list)


/* callbacks for delayed clipboard rendering */

GG_SLIST_HEAD(wmh_dx_callbacks, wmh_dx_callback);

struct wmh_dx_callback {
	UINT format;
	char *mime_type;
	ggiwmh_clipboard_callback *callback;
	void *user;
	int conv;
	GG_SLIST_ENTRY(wmh_dx_callback) list;
};

#define INIT_CALLBACKS(dxpriv)   GG_SLIST_INIT(&(dxpriv)->callbacks)
#define FIRST_CALLBACK(dxpriv)   GG_SLIST_FIRST(&(dxpriv)->callbacks)
#define NEXT_CALLBACK(dxpriv,v)  GG_SLIST_NEXT((v), list)
#define ADD_CALLBACK(dxpriv,v) \
                GG_SLIST_INSERT_HEAD(&(dxpriv)->callbacks, (v), list)
#define DEL_HEAD_CALLBACK(dxpriv) \
                GG_SLIST_REMOVE_HEAD(&(dxpriv)->callbacks, list)
#define FOREACH_CALLBACK(v,dxpriv) \
                GG_SLIST_FOREACH((v), &(dxpriv)->callbacks, list)


struct wmh_dx_priv {
	uint32_t opened;
	struct gg_observer *observer;
	struct wmh_dx_clipboard_types clip_types;
	struct wmh_dx_callbacks callbacks;
	int utf16;
	int utf16_conv;
	HGLOBAL utf16_handle;
	int emu_utf8;
};

int GGIwmh_directx_cliprender(struct wmh_context *ctxt, UINT format);

#endif /* _GGI_DISPLAY_DIRECTXWMH_H */
