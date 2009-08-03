/* $Id: clip.c,v 1.5 2009/08/03 17:38:34 pekberg Exp $
******************************************************************************

   Graphics library for GGI. X11 clipboard stuff.

   Copyright (C) 2009 Peter Rosin	[peda@lysator.liu.se]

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
#include "xwmh.h"
#include <string.h>
#include <X11/Xatom.h>
#include <ggi/internal/wmh_debug.h>

#define TIME_GT(a,b)                                                \
	(((a).tv_sec > (b).tv_sec) ||                               \
	(((a).tv_sec == (b).tv_sec) && (a).tv_usec > (b).tv_usec))

static const char clip_x11[] = "x-ggiclipboard-x11/";


static Atom
lookup_target_add(struct wmh_context *ctxt, const char *mime_type)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	ggi_x_priv *priv = GGIX_PRIV(ctxt->vis);
	const char *atom = mime_type;

	if (!strncmp(clip_x11, mime_type, sizeof(clip_x11) - 1))
		atom += sizeof(clip_x11) - 1;
	else if (!strcmp(GGIWMH_MIME_TEXT_UTF8, mime_type))
		return wmh_priv->xa_utf8_string;
	else if (!strcmp(GGIWMH_MIME_TEXT, mime_type))
		return wmh_priv->xa_text;
	else if (!strcmp(GGIWMH_MIME_TEXT_ISO_8859_1, mime_type))
		return XA_STRING;

	return XInternAtom(priv->disp, atom, False);
}

static Bool
property_notify(Display *disp, XEvent *event, XPointer arg)
{
	Atom atom = *(Atom *)arg;

	if (event->type != PropertyNotify)
		return False;
	if (event->xproperty.atom != atom)
		return False;

	return True;
}

static int
clipopen_add(struct wmh_context *ctxt, uint32_t flags)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	struct WMH_x_clip *clip;
	ggi_x_priv *priv = GGIX_PRIV(ctxt->vis);
	XEvent xev;
	uint8_t x = 'x';
	struct ggiwmh_x_selection *clipboard;
	Atom selection;

	if ((flags & GGIWMH_CLIPBOARD_ADD_ALL) == GGIWMH_CLIPBOARD_ADD_ALL) {
		selection = wmh_priv->xa_clipboard;
		clipboard = &wmh_priv->clipboard;
		wmh_priv->mirrored = 1;
	}
	else if (flags & GGIWMH_CLIPBOARD_ADD) {
		selection = wmh_priv->xa_clipboard;
		clipboard = &wmh_priv->clipboard;
		if (wmh_priv->mirrored) {
			struct ggiwmh_x_selection *primary;
			primary = &wmh_priv->primary;
			primary->acquire_time = clipboard->acquire_time;
			while (FIRST_CLIP(primary)) {
				clip = FIRST_CLIP(primary);
				DEL_HEAD_CLIP(primary);
				free(clip->mime_type);
				free(clip->data);
				free(clip);
			}
			while (FIRST_CLIP(clipboard)) {
				clip = FIRST_CLIP(clipboard);
				DEL_HEAD_CLIP(clipboard);
				ADD_CLIP(primary, clip);
			}
			primary->time = clipboard->time;
			primary->targets = clipboard->targets;
		}
		wmh_priv->mirrored = 0;
	}
	else if (flags & GGIWMH_SELECTION_ADD) {
		selection = XA_PRIMARY;
		clipboard = &wmh_priv->primary;
		wmh_priv->mirrored = 0;
	}
	else
		return GGI_ENOTALLOC;

	/* get server timestamp */
	XChangeProperty(priv->disp, priv->win, wmh_priv->xa_ggiwmh, XA_STRING,
		8, PropModeReplace, &x, 1);
	XIfEvent(priv->disp, &xev, property_notify,
		(XPointer)&wmh_priv->xa_ggiwmh);

	/* claim selection ownership */
	XSetSelectionOwner(priv->disp, selection, priv->win,
		xev.xproperty.time);
	if (priv->win != XGetSelectionOwner(priv->disp, selection)) {
		DPRINT_MISC("XSetSelectionOwner failed\n");
		return GGI_EUNKNOWN;
	}

	if (wmh_priv->mirrored) {
		XSetSelectionOwner(priv->disp, XA_PRIMARY, priv->win,
			xev.xproperty.time);
		if (priv->win != XGetSelectionOwner(priv->disp, XA_PRIMARY)) {
			DPRINT_MISC("XSetSelectionOwner failed\n");
			XSetSelectionOwner(priv->disp, selection, priv->win,
				xev.xproperty.time);
			return GGI_EUNKNOWN;
		}
	}

	clipboard->acquire_time = xev.xproperty.time;

	while (FIRST_CLIP(clipboard)) {
		clip = FIRST_CLIP(clipboard);
		DEL_HEAD_CLIP(clipboard);
		free(clip->mime_type);
		free(clip->data);
		free(clip);
	}
	clipboard->targets = 0;

	wmh_priv->opened = flags;

	return GGI_OK;
}

static int
is_mime_type(const char *name)
{
	const char *end;
	const char *tmp;

	end = strchr(name, ';');
	if (!end)
		end = name + strlen(name);
	tmp = strchr(name, '/');
	if (!tmp || tmp == name || tmp >= end - 1)
		// no slash embedded!
		return 0;
	tmp = strchr(tmp + 1, '/');
	if (tmp && tmp < end)
		// two slashes!
		return 0;
	tmp = strchr(name, ' ');
	if (tmp && tmp < end)
		// a space!
		return 0;

	return 1;
}

static void
handle_clipboard_target(struct wmh_context *ctxt, Atom target)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	ggi_x_priv *priv = GGIX_PRIV(ctxt->vis);
	const char *mime_type = NULL;
	struct wmh_clipboard_type *ctype;
	char *name;

	if (target == wmh_priv->xa_targets)
		return;
	else if (target == wmh_priv->xa_multiple)
		return;
	else if (target == wmh_priv->xa_utf8_string)
		mime_type = GGIWMH_MIME_TEXT_UTF8;
	else if (target == XA_STRING)
		mime_type = GGIWMH_MIME_TEXT_ISO_8859_1;
	else if (target == wmh_priv->xa_text)
		mime_type = GGIWMH_MIME_TEXT;

	ctype = calloc(1, sizeof(*ctype));
	if (!ctype)
		return;

	if (mime_type)
		ctype->mime_type = strdup(mime_type);
	else {
		name = XGetAtomName(priv->disp, target);
		if (!is_mime_type(name)) {
			size_t len = strlen(name) + 1;
			ctype->mime_type = malloc(sizeof(clip_x11) + len);
			if (ctype->mime_type) {
				ggstrlcpy(ctype->mime_type, clip_x11,
					sizeof(clip_x11) + len);
				ggstrlcat(ctype->mime_type, name,
					sizeof(clip_x11) + len);
			}
		}
		else
			ctype->mime_type = strdup(name);
		XFree(name);
	}

	if (!ctype->mime_type) {
		free(ctype);
		return;
	}
	wmh_ADD_CLIP_TYPE(ctxt, ctype);
}

struct selection_match {
	Window requestor;
	Atom selection;
	Atom target;
	Time time;
};

static Bool
selection_notify(Display *disp, XEvent *event, XPointer arg)
{
	struct selection_match *sel = (struct selection_match *)arg;

	if (event->type != SelectionNotify)
		return False;
	if (event->xselection.requestor != sel->requestor)
		return False;
	if (event->xselection.selection != sel->selection)
		return False;
	if (event->xselection.target != sel->target)
		return False;
	if (event->xselection.time != sel->time)
		return False;

	return True;
}

static int
clipopen_get(struct wmh_context *ctxt, uint32_t flags)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	ggi_x_priv *priv = GGIX_PRIV(ctxt->vis);
	struct WMH_x_clip *clip;
	int res;
	uint8_t x = 'x';
	XEvent xev;
	struct timeval end;
	struct selection_match sel;
	Atom type;
	int format;
	unsigned long nitems;
	unsigned long tail;
	unsigned long i;
	uint8_t *prop;
	struct ggiwmh_x_selection *clipboard;
	Atom selection;

	if (flags & GGIWMH_CLIPBOARD_GET) {
		selection = wmh_priv->xa_clipboard;
		clipboard = &wmh_priv->clipboard;
	}
	else if (flags & GGIWMH_SELECTION_GET) {
		selection = XA_PRIMARY;
		if (wmh_priv->mirrored)
			clipboard = &wmh_priv->clipboard;
		else
			clipboard = &wmh_priv->primary;
	}
	else
		return GGI_ENOTALLOC;

	/* Zap previous list */
	while (wmh_FIRST_CLIP_TYPE(ctxt)) {
		struct wmh_clipboard_type *ctype = wmh_FIRST_CLIP_TYPE(ctxt);
		wmh_DEL_CLIP_TYPE(ctxt, ctype);
		free(ctype->mime_type);
		free(ctype);
	}

	if (priv->win == XGetSelectionOwner(priv->disp, selection)) {
		/* I'm clipboard owner, grab a local copy... */
		struct wmh_clipboard_type *ctype;
		FOREACH_CLIP(clip, clipboard) {
			ctype = calloc(1, sizeof(*ctype));
			if (!ctype)
				continue;
			ctype->mime_type = strdup(clip->mime_type);
			if (!ctype->mime_type) {
				free(ctype);
				continue;
			}
			wmh_ADD_CLIP_TYPE(ctxt, ctype);
		}
		goto done;
	}

	/* get server timestamp */
	XChangeProperty(priv->disp, priv->win, wmh_priv->xa_ggiwmh, XA_STRING,
		8, PropModeReplace, &x, 1);
	XIfEvent(priv->disp, &xev, property_notify,
		(XPointer)&wmh_priv->xa_ggiwmh);

	clipboard->time = xev.xproperty.time;

	/* request selection */
	XDeleteProperty(priv->disp, priv->win, wmh_priv->xa_ggiwmh_clip);
	XConvertSelection(priv->disp, selection, wmh_priv->xa_targets,
		wmh_priv->xa_ggiwmh_clip, priv->win, xev.xproperty.time);

	sel.requestor = priv->win;
	sel.selection = selection;
	sel.target = wmh_priv->xa_targets;
	sel.time = xev.xproperty.time;

	ggCurTime(&end);
	end.tv_sec += 3;
	while (!XCheckIfEvent(priv->disp, &xev,
		selection_notify, (XPointer)&sel))
	{
		struct timeval now;
		ggCurTime(&now);
		if (TIME_GT(now, end))
			goto done;
		ggUSleep(50000);
	}

	if (xev.xselection.property == None)
		goto done;

	res = XGetWindowProperty(priv->disp, priv->win,
		wmh_priv->xa_ggiwmh_clip, 0, 400, False, XA_ATOM,
		&type, &format, &nitems, &tail, &prop);
	XDeleteProperty(priv->disp, priv->win, wmh_priv->xa_ggiwmh_clip);
	if (res != Success || type == None || format != 32)
		goto done;
	for (i = 0; i < nitems; ++i)
		handle_clipboard_target(ctxt, ((Atom *)prop)[i]);
	if (prop)
		XFree(prop);

done:
	wmh_priv->opened = flags;
	return GGI_OK;
}

static void
add_implicit(struct wmh_context *ctxt)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	struct WMH_x_clip *clip;
	int implicit = 3;
	struct WMH_x_clip *ascii = NULL;
	struct ggiwmh_x_selection *clipboard;

	if (wmh_priv->opened & GGIWMH_CLIPBOARD_ADD)
		clipboard = &wmh_priv->clipboard;
	else if (wmh_priv->opened & GGIWMH_SELECTION_ADD)
		clipboard = &wmh_priv->primary;
	else
		return;

	FOREACH_CLIP(clip, clipboard) {
		if (!strcmp(clip->mime_type, GGIWMH_MIME_TEXT_UTF8))
			implicit &= ~1;
		if (!strcmp(clip->mime_type, GGIWMH_MIME_TEXT_ISO_8859_1))
			implicit &= ~2;
		if (!strcmp(clip->mime_type, GGIWMH_MIME_TEXT))
			ascii = clip;
	}
	if (!ascii || !implicit)
		return;

	if (implicit & 1) {
		if (ascii->callback) {
			WMH_x_clipaddcb(ctxt, GGIWMH_MIME_TEXT_UTF8,
				ascii->callback, ascii->user);
		}
		else {
			WMH_x_clipadd(ctxt, GGIWMH_MIME_TEXT_UTF8,
				ascii->data, ascii->size);
		}
	}

	if (implicit & 2) {
		if (ascii->callback) {
			WMH_x_clipaddcb(ctxt, GGIWMH_MIME_TEXT_ISO_8859_1,
				ascii->callback, ascii->user);
		}
		else {
			WMH_x_clipadd(ctxt, GGIWMH_MIME_TEXT_ISO_8859_1,
				ascii->data, ascii->size);
		}
	}
}

static int
handle_selection_request(struct wmh_context *ctxt,
	struct gii_xwin_cmddata_selection *selection)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	ggi_x_priv *priv = GGIX_PRIV(ctxt->vis);
	struct WMH_x_clip *clip;
	struct ggiwmh_x_selection *clipboard;

	char *sel = XGetAtomName(priv->disp, selection->selection);
	char *target = XGetAtomName(priv->disp, selection->target);
	char *property = NULL;
	if (selection->property) {
		property = XGetAtomName(priv->disp,
			selection->property);
	}
	DPRINT_MISC("cliprender (req=%d, sel=%s, target=%s, prop=%s)\n",
		selection->requestor, sel, target,
		property ? property : "(None)");
	XFree(sel);
	XFree(target);
	if (property)
		XFree(property);

	if (selection->selection == XA_PRIMARY) {
		if (wmh_priv->mirrored) {
			DPRINT_MISC("clipboard is mirrored to primary\n");
			clipboard = &wmh_priv->clipboard;
		}
		else
			clipboard = &wmh_priv->primary;
	}
	else if (selection->selection == wmh_priv->xa_clipboard)
		clipboard = &wmh_priv->clipboard;
	else {
		DPRINT_MISC("Selection not active\n");
		return GGI_ENOTALLOC;
	}

	if (!clipboard->acquire_time) {
		DPRINT_MISC("no acquire time\n");
		return GGI_ENOTALLOC;
	}
	if (selection->time != CurrentTime &&
		selection->time < clipboard->acquire_time)
	{
		DPRINT_MISC("request from before acquire time\n");
		return GGI_ENOMATCH;
	}

	if (selection->property == None) {
		if (selection->target == wmh_priv->xa_multiple)
			return GGI_EARGINVAL;
		DPRINT_MISC("Old requestor detected, store in target...\n");
		selection->property = selection->target;
	}

	if (selection->target == wmh_priv->xa_targets) {
		Atom *targets;
		int i = 0;

		targets = malloc((2 + clipboard->targets) * sizeof(Atom));
		if (!targets)
			return GGI_ENOMEM;
		targets[i++] = wmh_priv->xa_targets;
		targets[i++] = wmh_priv->xa_multiple;
		FOREACH_CLIP(clip, clipboard)
			targets[i++] = clip->target;

		XChangeProperty(priv->disp, selection->requestor,
			selection->property, XA_ATOM, 32, PropModeReplace,
			(uint8_t *)targets, 2 + clipboard->targets);
		return GGI_OK;
	}

	if (selection->target == wmh_priv->xa_multiple) {
		Atom type;
		int format;
		unsigned long nitems;
		unsigned long tail;
		unsigned char *value = NULL;
		Atom *pairs;
		unsigned long i;
		if (XGetWindowProperty(priv->disp, selection->requestor,
			selection->property, 0, 0, False, AnyPropertyType,
			&type, &format, &nitems, &tail, &value))
		{
			return GGI_EUNKNOWN;
		}
		if (value)
			XFree(value);
		value = NULL;
		if (XGetWindowProperty(priv->disp, selection->requestor,
			selection->property, 0, (tail + 3) / 4, False,
			wmh_priv->xa_atom_pair,
			&type, &format, &nitems, &tail, &value))
		{
			return GGI_EUNKNOWN;
		}
		if (format != 32) {
			XFree(value);
			return GGI_EARGINVAL;
		}
		if (nitems % 2) {
			XFree(value);
			return GGI_EARGINVAL;
		}
		pairs = (Atom *)value;
		for (i = 0; i < nitems; i += 2) {
			struct gii_xwin_cmddata_selection one_selection;

			one_selection = *selection;
			one_selection.target = pairs[i];
			one_selection.property = pairs[i + 1];

			if (one_selection.property == None)
				continue;

			if (handle_selection_request(ctxt, &one_selection))
				pairs[i + 1] = None;

			XChangeProperty(priv->disp, selection->requestor,
				selection->property, wmh_priv->xa_atom_pair,
				32, PropModeReplace, value, nitems);
		}
		XFree(pairs);
		return GGI_OK;
	}

	FOREACH_CLIP(clip, clipboard) {
		if (selection->target == clip->target)
			break;
	}

	if (!clip)
		return GGI_ENOTFOUND;

	if (clip->callback) {
		int res;
		size_t size;
		void *data;

		DPRINT_MISC("- render callback\n");
		res = clip->callback(clip->user, clip->mime_type,
			NULL, &size);
		if (res < 0)
			return res;
		DPRINT_MISC("- size %d\n", size);
		data = malloc(size);
		if (!data)
			return GGI_ENOMEM;
		DPRINT_MISC("- address %p\n", data);

		res = clip->callback(clip->user, clip->mime_type,
			data, &size);
		if (res < 0) {
			DPRINT_MISC("- callback failed %d\n", res);
			return res;
		}
		XChangeProperty(priv->disp, selection->requestor,
			selection->property, selection->target, 8,
			PropModeReplace, data, size);
		free(data);
		return GGI_OK;
	}

	XChangeProperty(priv->disp, selection->requestor,
		selection->property, selection->target, 8,
		PropModeReplace, clip->data, clip->size);
	return GGI_OK;
}

int
WMH_x_cliprender(struct wmh_context *ctxt,
	struct gii_xwin_cmddata_selection *selection)
{
	ggi_x_priv *priv = GGIX_PRIV(ctxt->vis);
	XEvent xev;
	int res;

	xev.type = SelectionNotify;
	xev.xselection.requestor = selection->requestor;
	xev.xselection.selection = selection->selection;
	xev.xselection.target = selection->target;
	xev.xselection.property = selection->property;
	xev.xselection.time = selection->time;

	res = handle_selection_request(ctxt, selection);

	if (res)
		xev.xselection.property = None;
	else if (selection->property == None)
		xev.xselection.property = selection->target;

	XSendEvent(priv->disp, selection->requestor,
		False, NoEventMask, &xev);
	XFlush(priv->disp);
	return res;
}

int
WMH_x_clipclear(struct wmh_context *ctxt,
	struct gii_xwin_cmddata_selection *selection)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	ggi_x_priv *priv = GGIX_PRIV(ctxt->vis);
	gii_event ev;
	struct ggiwmh_x_selection *clipboard = NULL;
	int code;

	if (priv->win != selection->owner)
		return 0;

	if (!priv->inp)
		return 0;

	if (selection->selection == XA_PRIMARY) {
		code = GII_SLI_CODE_WMH_SELECTION_DESTROY;
		if (wmh_priv->mirrored)
			wmh_priv->mirrored = 0;
		else
			clipboard = &wmh_priv->primary;
	}
	else if (selection->selection == wmh_priv->xa_clipboard) {
		code = GII_SLI_CODE_WMH_CLIPBOARD_DESTROY;
		clipboard = &wmh_priv->clipboard;
	}
	else
		return 0;

	if (clipboard)
		clipboard->acquire_time = 0;

	ev.any.size = sizeof(gii_fromapi_nodata_event);
	ev.any.type = evFromAPI;
	ev.fromapi.api_id = libggiwmh->id;
	ev.fromapi.code = code;
	ggControl(priv->inp->channel, GII_CMDCODE_INJECT_EVENT, &ev);

	if (wmh_priv->mirrored) {
		ev.fromapi.code = GII_SLI_CODE_WMH_SELECTION_DESTROY;
		ggControl(priv->inp->channel, GII_CMDCODE_INJECT_EVENT, &ev);
	}

	return 0;
}

int
WMH_x_clipopen(struct wmh_context *ctxt, uint32_t flags)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	int ret = GGI_EARGINVAL;

	DPRINT_MISC("clip_open %u\n", flags);

	flags &= GGIWMH_CLIPBOARD_ADD | GGIWMH_CLIPBOARD_GET |
		GGIWMH_SELECTION_ADD | GGIWMH_SELECTION_GET;
	if (!flags)
		return ret;
	if (flags & GGIWMH_CLIPBOARD_ADD_ALL &&
		flags & ~GGIWMH_CLIPBOARD_ADD_ALL)
	{
		return ret;
	}
	if (flags & GGIWMH_CLIPBOARD_GET && flags & ~GGIWMH_CLIPBOARD_GET)
		return ret;
	if (flags & GGIWMH_SELECTION_GET && flags & ~GGIWMH_SELECTION_GET)
		return ret;

	if (wmh_priv->opened) {
		DPRINT_MISC("clipboard busy\n");
		return GGI_EBUSY;
	}

	if (flags & GGIWMH_CLIPBOARD_ADD_ALL)
		ret = clipopen_add(ctxt, flags);
	else if (flags & (GGIWMH_CLIPBOARD_GET | GGIWMH_SELECTION_GET))
		ret = clipopen_get(ctxt, flags);

	return ret;
}

int
WMH_x_clipclose(struct wmh_context *ctxt)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;

	DPRINT_MISC("clip_close\n");

	if (wmh_priv->opened & (GGIWMH_CLIPBOARD_ADD | GGIWMH_SELECTION_ADD))
		add_implicit(ctxt);

	if (!wmh_priv->opened)
		return GGI_ENOTALLOC;

	wmh_priv->opened = 0;

	return GGI_OK;
}

int
WMH_x_clipadd(struct wmh_context *ctxt,
	const char *mime_type, const void *data, size_t size)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	struct WMH_x_clip *clip;
	Atom target;
	struct ggiwmh_x_selection *clipboard;

	DPRINT_MISC("clip_add, type \"%s\"\n", mime_type);

	if (wmh_priv->opened & GGIWMH_CLIPBOARD_ADD)
		clipboard = &wmh_priv->clipboard;
	else if (wmh_priv->opened & GGIWMH_SELECTION_ADD)
		clipboard = &wmh_priv->primary;
	else
		return GGI_ENOTALLOC;

	if (size == GGIWMH_CLIPBOARD_STRLEN)
		size = strlen(data);

	target = lookup_target_add(ctxt, mime_type);
	if (!target) {
		DPRINT_MISC("- lookup_target failed\n");
		return GGI_ENOMATCH;
	}
	DPRINT_MISC("- target %d\n", target);

	clip = malloc(sizeof(*clip));
	if (!clip)
		return GGI_ENOMEM;
	clip->callback = NULL;
	clip->target = target;
	clip->mime_type = strdup(mime_type);
	if (!clip->mime_type) {
		free(clip);
		return GGI_ENOMEM;
	}
	clip->data = malloc(size + 1);
	if (!clip->data) {
		free(clip->mime_type);
		free(clip);
		return GGI_ENOMEM;
	}
	memcpy(clip->data, data, size);
	clip->data[size] = 0;
	clip->size = size;
	++clipboard->targets;

	ADD_CLIP(clipboard, clip);
	return GGI_OK;
}

int
WMH_x_clipaddcb(struct wmh_context *ctxt,
	const char *mime_type,
	ggiwmh_clipboard_callback *callback, void *user)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	struct WMH_x_clip *clip;
	Atom target;
	struct ggiwmh_x_selection *clipboard;

	DPRINT_MISC("clip_addcb, type \"%s\"\n", mime_type);

	if (wmh_priv->opened & GGIWMH_CLIPBOARD_ADD)
		clipboard = &wmh_priv->clipboard;
	else if (wmh_priv->opened & GGIWMH_SELECTION_ADD)
		clipboard = &wmh_priv->primary;
	else
		return GGI_ENOTALLOC;

	target = lookup_target_add(ctxt, mime_type);
	if (!target) {
		DPRINT_MISC("- lookup_target failed\n");
		return GGI_ENOMATCH;
	}
	DPRINT_MISC("- target %d\n", target);

	clip = malloc(sizeof(*clip));
	if (!clip)
		return GGI_ENOMEM;
	clip->data = NULL;
	clip->size = 0;
	clip->target = target;
	clip->mime_type = strdup(mime_type);
	if (!clip->mime_type) {
		free(clip);
		return GGI_ENOMEM;
	}
	clip->callback = callback;
	clip->user = user;
	++clipboard->targets;

	ADD_CLIP(clipboard, clip);
	return GGI_OK;
}

int
WMH_x_clipget(struct wmh_context *ctxt,
	const char *mime_type, void *data, size_t *size)
{
	struct ggiwmh_x_priv *wmh_priv = ctxt->priv;
	ggi_x_priv *priv = GGIX_PRIV(ctxt->vis);
	struct WMH_x_clip *clip;
	size_t copy;
	int res;
	Atom target;
	XEvent xev;
	struct timeval end;
	struct selection_match sel;
	Atom type;
	int format;
	unsigned long nitems;
	unsigned long tail;
	uint8_t *prop = NULL;
	struct ggiwmh_x_selection *clipboard;
	Atom selection;

	DPRINT_MISC("clip_get, type \"%s\"\n", mime_type);

	if (wmh_priv->opened & GGIWMH_CLIPBOARD_GET) {
		selection = wmh_priv->xa_clipboard;
		clipboard = &wmh_priv->clipboard;
	}
	else if (wmh_priv->opened & GGIWMH_SELECTION_GET) {
		selection = XA_PRIMARY;
		if (wmh_priv->mirrored)
			clipboard = &wmh_priv->clipboard;
		else
			clipboard = &wmh_priv->primary;
	}
	else
		return GGI_ENOTALLOC;

	if (priv->win == XGetSelectionOwner(priv->disp, selection))
	{
		/* I'm selection owner, grab a local copy... */
		FOREACH_CLIP(clip, clipboard) {
			if (!strcmp(mime_type, clip->mime_type))
				break;
		}
		if (!clip)
			return GGI_ENOMATCH;

		if (clip->callback)
			return clip->callback(clip->user, mime_type,
				data, size);

		if (!data) {
			*size = clip->size;
			return GGI_OK;
		}

		if (*size < clip->size) {
			copy = *size;
			res = GGI_ENOSPACE;
		}
		else {
			copy = clip->size;
			res = GGI_OK;
		}

		*size = clip->size;
		memcpy(data, clip->data, copy);
		return res;
	}

	target = lookup_target_add(ctxt, mime_type);
	if (!target) {
		DPRINT_MISC("- lookup_target failed\n");
		return GGI_ENOMATCH;
	}
	DPRINT_MISC("- target %d\n", target);

	/* request selection */
	XDeleteProperty(priv->disp, priv->win, wmh_priv->xa_ggiwmh_clip);
	XConvertSelection(priv->disp, selection, target,
		wmh_priv->xa_ggiwmh_clip, priv->win, clipboard->time);

	sel.requestor = priv->win;
	sel.selection = selection;
	sel.target = target;
	sel.time = clipboard->time;

	ggCurTime(&end);
	end.tv_sec += 3;
	while (!XCheckIfEvent(priv->disp, &xev,
		selection_notify, (XPointer)&sel))
	{
		struct timeval now;
		ggCurTime(&now);
		if (TIME_GT(now, end))
			return GGI_EUNKNOWN;
		ggUSleep(50000);
	}

	if (xev.xselection.property == None)
		return GGI_EUNKNOWN;

	if (!data)
		*size = 0;
	res = XGetWindowProperty(priv->disp, priv->win,
		wmh_priv->xa_ggiwmh_clip, 0, (*size + 3) / 4, False,
		AnyPropertyType, &type, &format, &nitems, &tail, &prop);
	if (res != Success || type == None) {
		XDeleteProperty(priv->disp, priv->win,
			wmh_priv->xa_ggiwmh_clip);
		return GGI_EUNKNOWN;
	}
	if (!data) {
		*size = tail;
		tail = nitems = 0;
		goto out;
	}
	nitems *= format / 8;
	if (nitems < *size)
		*size = nitems;
	memcpy(data, prop, *size);
out:
	if (prop)
		XFree(prop);
	XDeleteProperty(priv->disp, priv->win, wmh_priv->xa_ggiwmh_clip);
	return tail || nitems > *size ? GGI_ENOSPACE : GGI_OK;
}
