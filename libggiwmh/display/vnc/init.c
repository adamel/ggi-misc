/* $Id: init.c,v 1.2 2008/02/07 11:14:43 pekberg Exp $
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]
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

#include <stdio.h>
#include <string.h>

#include "config.h"
#include "vncwmh.h"
#include <ggi/internal/wmh_debug.h>


/* Dummy function which returns GGI_ENOFUNC */
static int
dummyfunc(void)
{
	return GGI_ENOFUNC;
}

static struct wmh_ops wmh_vnc_ops = {
	(wmhfunc_move *) dummyfunc,
	(wmhfunc_resize *) dummyfunc,
	(wmhfunc_getpos *) dummyfunc,
	(wmhfunc_getsize *) dummyfunc,
	WMH_vnc_settitle,
	(wmhfunc_maximize *) dummyfunc,
	(wmhfunc_zorder *) dummyfunc,
	(wmhfunc_iconify *) dummyfunc,
	(wmhfunc_moveicon *) dummyfunc,
	(wmhfunc_seticontitle *) dummyfunc,
	(wmhfunc_allowresize *) dummyfunc,
	WMH_vnc_setflags,
	WMH_vnc_clipopen,
	WMH_vnc_clipclose,
	WMH_vnc_clipadd,
	WMH_vnc_clipaddcb,
	WMH_vnc_clipget
};

static int
WMH_vnc_exit(struct wmh_context *ctxt)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;

	if (!wmh_priv)
		return GGI_OK;

	if (wmh_priv->observer)
		ggDelObserver(wmh_priv->observer);

	while (FIRST_CLIP(wmh_priv)) {
		struct wmh_vnc_clip *c = FIRST_CLIP(wmh_priv);
		DEL_CLIP(wmh_priv, c);
		free(c->mime_type);
		free(c->data);
		free(c);
	}

	/* Zap previous list */
	while (wmh_FIRST_CLIP_TYPE(ctxt)) {
		struct wmh_clipboard_type *type;
		type = wmh_FIRST_CLIP_TYPE(ctxt);
		wmh_DEL_CLIP_TYPE(ctxt, type);
		free(type->mime_type);
		free(type);
	}

	return GGI_OK;
}


static int
vnc_observer(void *arg, uint32_t msg, void *data)
{
	struct wmh_context *ctxt = arg;
	ggi_vnc_priv *priv = VNC_PRIV(ctxt->vis);
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;
	uint32_t code = 0;

	switch (msg) {
	case GGI_VNC_CLIPBOARD:
		{
		struct ggi_vnc_cmddata_clipboard *clip = data;
		struct wmh_vnc_clip *content;
		size_t i;
		size_t j;

		if (wmh_priv->opened)
			/* should perhaps remember the new data when
			 * the clipboard is opened for getting, but the
			 * app shouldn't be keeping the clipboard open
			 * "for long", which should include not polling
			 * for input while the clipboard is opened.
			 * So, just drop new clip in case of conflict...
			 */
			break;

		if (!clip->size)
			break;

		for (i = j = 0; i < clip->size; ++i) {
			if (clip->data[i] == '\n')
				++j;
		}

		content = malloc(sizeof(*content));
		if (!content)
			break;
		content->mime_type = strdup(GGIWMH_MIME_TEXT);
		if (!content->mime_type) {
			free(content);
			break;
		}
		content->data = malloc(clip->size + j + 1);
		if (!content->data) {
			free(content->mime_type);
			free(content);
			break;
		}
		for (i = j = 0; i < clip->size; ++i) {
			if (clip->data[i] == '\n')
				content->data[j++] = '\r';
			content->data[j++] = clip->data[i];
		}
		if (content->data[j - 1])
			content->data[j++] = '\0';
		content->size = j;

		while (FIRST_CLIP(wmh_priv)) {
			struct wmh_vnc_clip *c = FIRST_CLIP(wmh_priv);
			DEL_CLIP(wmh_priv, c);
			free(c->mime_type);
			free(c->data);
			free(c);
		}

		ADD_CLIP(wmh_priv, content);

		if (_ggiWmhGetFlags(ctxt) & GGIWMHFLAG_CLIPBOARD_CHANGE)
			code = GII_SLI_CODE_WMH_CLIPBOARD_CHANGE;
		}
		break;
	}

	if (code) {
		gii_event ev;

		if (!priv->inp)
			return 0;

		ev.any.size = sizeof(gii_fromapi_nodata_event);
		ev.any.type = evFromAPI;
		ev.fromapi.api_id = libggiwmh->id;
		ev.fromapi.code = code;
		ggControl(priv->inp->channel,
			GII_VNC_INJECT_EVENT, &ev);
	}

	return 0;
}


static int
WMH_vnc_init(struct wmh_context *ctxt,
	const char *target, const char *args, void *argptr)
{
	struct wmh_vnc_priv *wmh_priv;

	DPRINT_MISC("WMH_vnc_init(%p, \"%s\", %p) called\n",
		ctxt->vis, args, argptr);

	wmh_priv = calloc(1, sizeof(*wmh_priv));
	if (!wmh_priv)
		return GGI_ENOMEM;
	ctxt->priv = wmh_priv;

	ctxt->ops = &wmh_vnc_ops;

	INIT_CLIPS(wmh_priv);

	wmh_priv->observer = ggObserve(ctxt->vis->instance.channel,
		vnc_observer, ctxt);

	ctxt->flags = 0x0;

	return GGI_OK;
}


struct wmh_module_context WMH_vnc = {
	GG_MODULE_INIT("display-vnc-wmh", 0, 1, WMH_MODULE_CONTEXT),
	WMH_vnc_init,
	WMH_vnc_exit
};

static struct wmh_module_context *_WMHdl_vnc[] = {
	&WMH_vnc,
	NULL
};


EXPORTFUNC
int WMHdl_vnc(int item, void **itemptr);
int WMHdl_vnc(int item, void **itemptr) {
	struct wmh_module_context ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct wmh_module_context ***)itemptr;
		*modulesptr = _WMHdl_vnc;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
