/* $Id: wmh.h,v 1.20 2007/08/14 11:10:29 pekberg Exp $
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

struct wmh_window;

typedef int (wmhfunc_move)(struct wmh_window *win, int x, int y);
typedef int (wmhfunc_resize)(struct wmh_window *win, int x, int y);
typedef int (wmhfunc_getpos)(struct wmh_window *win, int *x, int *y);
typedef int (wmhfunc_getsize)(struct wmh_window *win, int *x, int *y);
typedef int (wmhfunc_settitle)(struct wmh_window *win, const char *title);
typedef int (wmhfunc_maximize)(struct wmh_window *win, int xperc, int yperc);
typedef int (wmhfunc_zorder)(struct wmh_window *win, uint32_t command);
typedef int (wmhfunc_iconify)(struct wmh_window *win, int icon);
typedef int (wmhfunc_moveicon)(struct wmh_window *win, int x, int y);
typedef int (wmhfunc_seticontitle)(struct wmh_window *win, const char *title);
typedef int (wmhfunc_allowresize)(struct wmh_window *win,
				  int xmin,int ymin,
				  int xmax,int ymax,
				  int xstep,int ystep);
typedef int (wmhfunc_setflags)(struct wmh_window *win, uint32_t flags);


struct  wmh_window_ops {
	wmhfunc_move *move;
	wmhfunc_resize *resize;
	wmhfunc_getpos *getpos;
	wmhfunc_getsize	*getsize;
	wmhfunc_settitle *settitle;
	wmhfunc_maximize *maximize;
	wmhfunc_zorder *zorder;
	wmhfunc_iconify *iconify;
	wmhfunc_moveicon *moveicon;
	wmhfunc_seticontitle *seticontitle;
	wmhfunc_allowresize *allowresize;
	wmhfunc_setflags *setflags;
};


#define WMH_WINDOWFLAG_PUBLIC   0x0000ffff
#define WMH_WINDOWFLAG_PRIVATE  0xffff0000

#define WMH_WINDOWFLAG_OPENING  0x00010000
#define WMH_WINDOWFLAG_CLOSING  0x00020000

/*
 * A window is visual augmented with the wmh API.
 */
struct wmh_window {
	
	struct gg_plugin plugin;
	
	uint32_t flags;
	
	/* The visual that we manage */
	struct ggi_visual *vis;
	
	/*
	 * I choosed to let the modules handle the ops structure
	 * itself (usualy as a static struct), since it will probably
	 * not be really necessary to set up a stack of functions
	 * implemented in different modules (as in libggi).  - eric
	 */
	struct wmh_window_ops *ops;
	
	/* plugin private data */
	void *priv;
};


/*
 *  MODULE
 *
 * A wmh_module_window if a module that defines an initializer for a
 * wmh_window.
 */
typedef int (wmhfunc_window_init)(struct wmh_window *,
				  const char *,
				  const char *,
				  void *);
typedef int (wmhfunc_window_exit)(struct wmh_window *);


#define WMH_MODULE_WINDOW 0
struct wmh_module_window {
	
	struct gg_module module;
	
	wmhfunc_window_init *init; /* alloc priv and set up win->ops */
	wmhfunc_window_exit *exit; /* free priv */
};

#define WMH_PRIV(stem) STEM_API_PRIV(stem, libggiwmh)
#define WMH_WINDOW(stem) STEM_API_DATA(stem, libggiwmh, struct wmh_window*)

/*
******************************************************************************
 Mirror API as macros for use within targets
 The difference is, they expect a wmh_window rather than a stem as argument
******************************************************************************
*/

#define _ggiWmhMove(win, x, y)      (win)->ops->move((win), (x), (y))
#define _ggiWmhGetPos(win, x, y)    (win)->ops->getpos((win), (x), (y))
#define _ggiWmhResize(win, x, y)    (win)->ops->resize((win), (x), (y))
#define _ggiWmhGetSize(win, x, y)   (win)->ops->getsize((win), (x), (y))
#define _ggiWmhSetTitle(win, title) (win)->ops->settitle((win), (title))
#define _ggiWmhMaximize(win, xperc, yperc) \
	(win)->ops->maximize((win), (xperc), (yperc))
#define _ggiWmhZOrder(win, command) (win)->ops->zorder((win), (command))
#define _ggiWmhIconify(win, icon)   (win)->ops->iconify((win), (icon))
#define _ggiWmhMoveIcon(win, x, y)  (win)->ops->moveicon((win), (x), (y))
#define _ggiWmhSetIconTitle(win, title) \
	(win)->ops->seticontitle((win), (title))
#define _ggiWmhAllowResize(win, xmin, ymin, xmax, ymax, xstep, ystep) \
	(win)->ops->allowresize((win), \
		(xmin), (ymin), (xmax), (ymax), (xstep), (ystep))
#define _ggiWmhSetFlags(win, flags) (win)->ops->setflags((win), (flags))
#define _ggiWmhGetFlags(win)        ((win)->flags)

#endif /* _GGI_WMH_INT_H */
