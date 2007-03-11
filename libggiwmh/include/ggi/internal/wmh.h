/* $Id: wmh.h,v 1.15 2007/03/11 07:55:57 cegger Exp $
******************************************************************************

   LibGGI WMH extension internals

   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]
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

#ifndef _GGI_WMH_INT_H
#define _GGI_WMH_INT_H

#include <ggi/internal/ggi.h>
#include <ggi/wmh.h>

typedef int (ggiwmhfunc_move)(struct ggi_visual *vis,int x,int y);
typedef int (ggiwmhfunc_resize)(struct ggi_visual *vis,int x,int y);
typedef int (ggiwmhfunc_getpos)(struct ggi_visual *vis,int *x,int *y);
typedef int (ggiwmhfunc_getsize)(struct ggi_visual *vis,int *x,int *y);
typedef int (ggiwmhfunc_settitle)(struct ggi_visual *vis,const char *title);
typedef int (ggiwmhfunc_maximize)(struct ggi_visual *vis,int xperc,int yperc);
typedef int (ggiwmhfunc_zorder)(struct ggi_visual *vis, uint32_t command);
typedef int (ggiwmhfunc_iconify)(struct ggi_visual *vis,int icon);
typedef int (ggiwmhfunc_moveicon)(struct ggi_visual *vis,int x,int y);
typedef int (ggiwmhfunc_seticontitle)(struct ggi_visual *vis, const char *title);
typedef int (ggiwmhfunc_allowresize)(struct ggi_visual *vis,int xmin,int ymin,
					int xmax,int ymax,int xstep,int ystep);
typedef int (ggiwmhfunc_setflags)(struct ggi_visual *vis, uint32_t flags);

struct wmh_module;

/*  Module hook.
 */
typedef int (wmhfunc_mod_init)(struct wmh_module *, const char *, const char *, void *);

typedef int (wmhfunc_mod_close)(struct wmh_module *wmh_mod);

struct wmh_module_ops {
	wmhfunc_mod_close   *close;
};

#define WMH_MODFLAG_PUBLIC   0x0000ffff
#define WMH_MODFLAG_PRIVATE  0xffff0000

#define WMH_MODFLAG_OPENING  0x00010000
#define WMH_MODFLAG_CLOSING  0x00020000

struct wmh_module {
	/**  A source is a instance **/
	struct gg_instance instance;

	uint32_t              flags;

	/** This can safely change anytime. **/
	struct wmh_module_ops ops;
	void *priv;
};


typedef struct wmhpriv {
	ggiwmhfunc_move		*move;
	ggiwmhfunc_resize	*resize;
	ggiwmhfunc_getpos	*getpos;
	ggiwmhfunc_getsize	*getsize;
	ggiwmhfunc_settitle	*settitle;
	ggiwmhfunc_maximize	*maximize;
	ggiwmhfunc_zorder	*zorder;
	ggiwmhfunc_iconify	*iconify;
	ggiwmhfunc_moveicon	*moveicon;
	ggiwmhfunc_seticontitle *seticontitle;
	ggiwmhfunc_allowresize	*allowresize;
	ggiwmhfunc_setflags	*setflags;

	uint32_t flags;

	struct gg_instance *mod;

	void *priv;
} wmhpriv;


#define GGIWMH_PRIV(stem)	STEM_API_PRIV(stem,(libggiwmh))
#define LIBGGI_WMHEXT(vis)      ((wmhpriv *)(GGIWMH_PRIV(vis->instance.stem)))

#define LIBGGIWMH_FLAGS(vis)	(LIBGGI_WMHEXT(vis)->flags)

#endif /* _GGI_WMH_INT_H */
