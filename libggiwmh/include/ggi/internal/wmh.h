/* $Id: wmh.h,v 1.23 2008/01/10 00:18:17 cegger Exp $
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

struct wmh_context;

typedef int (wmhfunc_move)(struct wmh_context *ctxt, int x, int y);
typedef int (wmhfunc_resize)(struct wmh_context *ctxt, int x, int y);
typedef int (wmhfunc_getpos)(struct wmh_context *ctxt, int *x, int *y);
typedef int (wmhfunc_getsize)(struct wmh_context *ctxt, int *x, int *y);
typedef int (wmhfunc_settitle)(struct wmh_context *ctxt, const char *title);
typedef int (wmhfunc_maximize)(struct wmh_context *ctxt, int xperc, int yperc);
typedef int (wmhfunc_zorder)(struct wmh_context *ctxt, uint32_t command);
typedef int (wmhfunc_iconify)(struct wmh_context *ctxt, int icon);
typedef int (wmhfunc_moveicon)(struct wmh_context *ctxt, int x, int y);
typedef int (wmhfunc_seticontitle)(struct wmh_context *ctxt, const char *title);
typedef int (wmhfunc_allowresize)(struct wmh_context *ctxt,
				  int xmin,int ymin,
				  int xmax,int ymax,
				  int xstep,int ystep);
typedef int (wmhfunc_setflags)(struct wmh_context *ctxt, uint32_t flags);
typedef int (wmhfunc_clipopen)(struct wmh_context *ctxt, uint32_t flags);
typedef int (wmhfunc_clipclose)(struct wmh_context *ctxt);
typedef int (wmhfunc_clipadd)(struct wmh_context *ctxt,
			      const char *mime_type,
			      const void *data, size_t size);
typedef int (wmhfunc_clipaddcb)(struct wmh_context *ctxt,
				const char *mime_type,
				ggiwmh_clipboard_callback *callback,
				void *user);
typedef int (wmhfunc_clipget)(struct wmh_context *ctxt,
			      const char *mime_type,
			      void *data, size_t *size);


struct wmh_ops {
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
	wmhfunc_clipopen *clipopen;
	wmhfunc_clipclose *clipclose;
	wmhfunc_clipadd *clipadd;
	wmhfunc_clipaddcb *clipaddcb;
	wmhfunc_clipget *clipget;
};


#define WMH_CONTEXTFLAG_PUBLIC   0x0000ffff
#define WMH_CONTEXTFLAG_PRIVATE  0xffff0000

#define WMH_CONTEXTFLAG_OPENING  0x00010000
#define WMH_CONTEXTFLAG_CLOSING  0x00020000

GG_TAILQ_HEAD(wmh_clipboard_types, wmh_clipboard_type);

struct wmh_clipboard_type {
	char *mime_type;
	GG_TAILQ_ENTRY(wmh_clipboard_type) list;
};

#define wmh_INIT_CLIP_TYPES(ctxt)   GG_TAILQ_INIT(&(ctxt)->clip_types)
#define wmh_FIRST_CLIP_TYPE(ctxt)   GG_TAILQ_FIRST(&(ctxt)->clip_types)
#define wmh_NEXT_CLIP_TYPE(ctxt,v)  GG_TAILQ_NEXT((v), list)
#define wmh_ADD_CLIP_TYPE(ctxt,v) \
                GG_TAILQ_INSERT_TAIL(&(ctxt)->clip_types, (v), list)
#define wmh_DEL_CLIP_TYPE(ctxt,v) \
                GG_TAILQ_REMOVE(&(ctxt)->clip_types, (v), list)

/*
 * A context is visual augmented with the wmh API.
 */
struct wmh_context {
	struct gg_plugin plugin;
	
	uint32_t flags;
	
	/* The visual that we manage */
	struct ggi_visual *vis;

	struct wmh_clipboard_types clip_types;

	/*
	 * I choosed to let the modules handle the ops structure
	 * itself (usualy as a static struct), since it will probably
	 * not be really necessary to set up a stack of functions
	 * implemented in different modules (as in libggi).  - eric
	 */
	struct wmh_ops *ops;
	
	/* plugin private data */
	void *priv;
};


/*
 *  MODULE
 *
 * A wmh_module_context if a module that defines an initializer for a
 * wmh_context.
 */
typedef int (wmhfunc_context_init)(struct wmh_context *,
				  const char *,
				  const char *,
				  void *);
typedef int (wmhfunc_context_exit)(struct wmh_context *);


#define WMH_MODULE_CONTEXT	0
struct wmh_module_context {
	
	struct gg_module module;
	wmhfunc_context_init *init; /* alloc priv and set up ctxt->ops */
	wmhfunc_context_exit *exit; /* free priv */
};

#define WMH_PRIV(stem) STEM_API_PRIV(stem, libggiwmh)
#define WMH_CONTEXT(stem) STEM_API_DATA(stem, libggiwmh, struct wmh_context *)

/*
******************************************************************************
 Mirror API as macros for use within targets
 The difference is, they expect a wmh_context rather than a stem as argument
******************************************************************************
*/

#define _ggiWmhMove(ctxt, x, y)      (ctxt)->ops->move((ctxt), (x), (y))
#define _ggiWmhGetPos(ctxt, x, y)    (ctxt)->ops->getpos((ctxt), (x), (y))
#define _ggiWmhResize(ctxt, x, y)    (ctxt)->ops->resize((ctxt), (x), (y))
#define _ggiWmhGetSize(ctxt, x, y)   (ctxt)->ops->getsize((ctxt), (x), (y))
#define _ggiWmhSetTitle(ctxt, title) (ctxt)->ops->settitle((ctxt), (title))
#define _ggiWmhMaximize(ctxt, xperc, yperc) \
	(ctxt)->ops->maximize((ctxt), (xperc), (yperc))
#define _ggiWmhZOrder(ctxt, command) (ctxt)->ops->zorder((ctxt), (command))
#define _ggiWmhIconify(ctxt, icon)   (ctxt)->ops->iconify((ctxt), (icon))
#define _ggiWmhMoveIcon(ctxt, x, y)  (ctxt)->ops->moveicon((ctxt), (x), (y))
#define _ggiWmhSetIconTitle(ctxt, title) \
	(ctxt)->ops->seticontitle((ctxt), (title))
#define _ggiWmhAllowResize(ctxt, xmin, ymin, xmax, ymax, xstep, ystep) \
	(ctxt)->ops->allowresize((ctxt), \
		(xmin), (ymin), (xmax), (ymax), (xstep), (ystep))
#define _ggiWmhSetFlags(ctxt, flags) (ctxt)->ops->setflags((ctxt), (flags))
#define _ggiWmhGetFlags(ctxt)        ((ctxt)->flags)
#define _ggiWmhClipboardOpen(ctxt, flags) \
	(ctxt)->ops->clipopen((ctxt), (flags))
#define _ggiWmhClipboardClose(ctxt) \
	(ctxt)->ops->clipclose((ctxt))
#define _ggiWmhClipboardAdd(ctxt, type, data, size) \
	(ctxt)->ops->clipadd((ctxt), (type), (data), (size))
#define _ggiWmhClipboardAddCB(ctxt, type, callback, user) \
	(ctxt)->ops->clipaddcb((ctxt), (type), (callback), (user))
#define _ggiWmhClipboardGet(ctxt, type, data, size) \
	(ctxt)->ops->clipget((ctxt), (type), (data), (size))

#endif /* _GGI_WMH_INT_H */
