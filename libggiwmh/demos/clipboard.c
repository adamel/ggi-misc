/* $Id: clipboard.c,v 1.5 2009/08/03 16:04:34 pekberg Exp $
******************************************************************************

   Test program for the clipboard part of the WindowManagerHints extension.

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
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "config.h"
#include <ggi/gg.h>
#include <ggi/ggi.h>
#include <ggi/gii.h>

#include <ggi/wmh.h>

static int
clipboard_callback(void *user, const char *mime_type,
	void *data, size_t *size)
{
	char string[] = "on demand";

	if (!data) {
		*size = sizeof(string);
		return GGI_OK;
	}

	if (*size < sizeof(string)) {
		*size = sizeof(string);
		return GGI_ENOSPACE;
	}
	*size = sizeof(string);
	memcpy(data, string, sizeof(string));
	return GGI_OK;
}

static void
get(ggi_visual_t vis, uint32_t flag)
{
	int rc;
	struct ggiwmh_clipboard_type_iter cb_type_iter;
	void *data = NULL;
	size_t size;

	rc = ggiWmhClipboardOpen(vis, flag);
	if (rc < 0)
		return;

	/* loop once to dump available types... */
	ggiWmhClipboardTypeIter(vis, &cb_type_iter);
	GG_ITER_FOREACH(&cb_type_iter) {
		printf("type: %s\n", cb_type_iter.mime_type);
	}
	GG_ITER_DONE(&cb_type_iter);

	/* loop once more to grab a text, if available */
	ggiWmhClipboardTypeIter(vis, &cb_type_iter);
	GG_ITER_FOREACH(&cb_type_iter) {
		if (strcmp(cb_type_iter.mime_type, GGIWMH_MIME_TEXT_UTF8))
			continue;
		rc = ggiWmhClipboardGet(vis, cb_type_iter.mime_type,
			NULL, &size);
		if (rc != GGI_OK)
			continue;
		data = malloc(size + 1);
		if (!data)
			continue;
		rc = ggiWmhClipboardGet(vis, cb_type_iter.mime_type,
			data, &size);
		if (rc == GGI_OK) {
			((char *)data)[size] = 0;
			break;
		}
		free(data);
		data = NULL;
	}
	GG_ITER_DONE(&cb_type_iter);
	ggiWmhClipboardClose(vis);
	if (data) {
		printf("data: %s\n", (char *)data);
		free(data);
		data = NULL;
	}
}

static void
paste(ggi_visual_t vis)
{
	printf("examine clipboard\n");
	get(vis, GGIWMH_CLIPBOARD_GET);
}

static void
only(ggi_visual_t vis)
{
	int rc;

	printf("manipulate only clipboard\n");
	rc = ggiWmhClipboardOpen(vis, GGIWMH_CLIPBOARD_ADD);
	if (rc < 0)
		return;
	ggiWmhClipboardAdd(vis, GGIWMH_MIME_TEXT,
		"wmh-only-clipboard", GGIWMH_CLIPBOARD_STRLEN);
	ggiWmhClipboardAdd(vis, "application/x-wmh-clipboard-demo",
		"only data", GGIWMH_CLIPBOARD_STRLEN);
	ggiWmhClipboardClose(vis);
}

static void
copy(ggi_visual_t vis)
{
	int rc;

	printf("manipulate all clipboards\n");
	rc = ggiWmhClipboardOpen(vis, GGIWMH_CLIPBOARD_ADD_ALL);
	if (rc < 0)
		return;
	ggiWmhClipboardAdd(vis, GGIWMH_MIME_TEXT,
		"wmh-clipboard", GGIWMH_CLIPBOARD_STRLEN);
	ggiWmhClipboardAdd(vis, "application/x-wmh-clipboard-demo",
		"test data", GGIWMH_CLIPBOARD_STRLEN);
	ggiWmhClipboardClose(vis);
}

static void
copy_delayed(ggi_visual_t vis)
{
	int rc;

	printf("manipulate clipboard\n");
	rc = ggiWmhClipboardOpen(vis, GGIWMH_CLIPBOARD_ADD);
	if (rc < 0)
		return;
	ggiWmhClipboardAddCB(vis, GGIWMH_MIME_TEXT,
		clipboard_callback, NULL);
	ggiWmhClipboardClose(vis);
}

static void
selection(ggi_visual_t vis)
{
	int rc;

	printf("manipulate selection\n");
	rc = ggiWmhClipboardOpen(vis, GGIWMH_SELECTION_ADD);
	if (rc < 0)
		return;
	ggiWmhClipboardAdd(vis, GGIWMH_MIME_TEXT,
		"wmh-selection", GGIWMH_CLIPBOARD_STRLEN);
	ggiWmhClipboardAdd(vis, "application/x-wmh-clipboard-demo",
		"selection data", GGIWMH_CLIPBOARD_STRLEN);
	ggiWmhClipboardClose(vis);
}

static void
middle(ggi_visual_t vis)
{
	printf("examine selection\n");
	get(vis, GGIWMH_SELECTION_GET);
}

int
main(int argc, const char *argv[])
{
	int rc;
	ggi_visual_t vis;
	ggi_color col;
	ggi_mode mode;
	int width, height;
	int running = 1;

	/* Initialize LibGG */
	if (ggInit() != 0) {
		fprintf(stderr, "Unable to initialize LibGG\n");
		exit(1);
	}

	vis = ggNewStem(libgii, libggi, libggiwmh, NULL);
	if (vis == NULL) {
		fprintf(stderr, "%s: unable to create new stem.\n",
			argv[0]);
		exit(1);
	}

	/* Open the default visual */
	rc = ggiOpen(vis, NULL);
	if (rc < 0)
		ggPanic("Unable to open default visual\n");

	/* Set a title that appears when the window appears */
	ggiWmhSetTitle(vis, "clipboard");

	/* Turn on asynchronous mode (which should always be used) */
	ggiSetFlags(vis, GGIFLAG_ASYNC);

	/* Check the default mode */
	rc = ggiCheckSimpleMode(vis,
		GGI_AUTO, GGI_AUTO, GGI_AUTO, GT_AUTO, &mode);
	if (rc < 0)
		ggPanic("Unable to check default mode\n");

	/* Set the default mode */
	if (ggiSetMode(vis, &mode) < 0)
		ggPanic("Unable to set default mode\n");

	/* Set foreground color to white */
	col.r = 0xffff;
	col.g = 0xffff;
	col.b = 0xffff;
	ggiSetGCForeground(vis, ggiMapColor(vis, &col));

	/* Check what mode we actually got */
	ggiGetMode(vis, &mode);
	width = mode.visible.x;
	height = mode.visible.y;

	ggiWmhAddFlags(vis,
		GGIWMHFLAG_CATCH_CLOSE | GGIWMHFLAG_CLIPBOARD_CHANGE);

	while (running) {
		int n;
		giiEventPoll(vis, emAll, NULL);
		n = giiEventsQueued(vis, emAll);
		while (running && n--) {
			gii_event ev;
			giiEventRead(vis, &ev, emAll);
			switch(ev.any.type) {
			case evFromAPI:
				if (ev.fromapi.api_id != libggiwmh->id)
					break;
				switch (ev.fromapi.code) {
				case GII_SLI_CODE_WMH_CLOSEREQUEST:
					running = 0;
					break;
				case GII_SLI_CODE_WMH_CLIPBOARD_DESTROY:
					printf("no longer clipboard owner\n");
					break;
				case GII_SLI_CODE_WMH_CLIPBOARD_CHANGE:
					printf("clipboard change\n");
					break;
				case GII_SLI_CODE_WMH_SELECTION_DESTROY:
					printf("no longer selection owner\n");
					break;
				case GII_SLI_CODE_WMH_SELECTION_CHANGE:
					printf("selection change\n");
					break;
				}
				break;
			case evKeyPress:
				if (tolower(ev.key.sym) == 'p')
					paste(vis);
				if (tolower(ev.key.sym) == 'o')
					only(vis);
				if (tolower(ev.key.sym) == 'c')
					copy(vis);
				if (tolower(ev.key.sym) == 'd')
					copy_delayed(vis);
				if (tolower(ev.key.sym) == 'm')
					middle(vis);
				if (tolower(ev.key.sym) == 's')
					selection(vis);
				if (tolower(ev.key.sym) == 'q')
					running = 0;
				break;
			case evPtrButtonPress:
				if (ev.pbutton.button == GII_PBUTTON_MIDDLE)
					middle(vis);
				break;
			}
		}
	}

	/* Close visual */
	ggiClose(vis);

	ggDelStem(vis);

	/* Deinitialize LibGG */
	ggExit();

	return 0;
}
