/* $Id: wmh.h,v 1.17 2009/08/03 16:04:34 pekberg Exp $
******************************************************************************

   LibGGI WMH extension API header file

   Copyright (C) 2001 Andreas Beck	[becka@ggi-project.org]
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

#ifndef _GGI_WMH_H
#define _GGI_WMH_H

#include <ggi/ggi.h>
#include <ggi/wmh-defs.h>

__BEGIN_DECLS

GGIWMHAPIVAR struct gg_api *libggiwmh;

/* Get the master config dir
 */
GGIWMHAPIFUNC const char *ggiWmhGetConfDir(void);

/* Enter and leave the library
 */
GGIWMHAPIFUNC int ggiWmhInit(void);
GGIWMHAPIFUNC int ggiWmhExit(void);

GGIWMHAPIFUNC int ggiWmhAttach(struct gg_stem *);
GGIWMHAPIFUNC int ggiWmhDetach(struct gg_stem *);

/* Moving/Resizing the window
 */
GGIWMHAPIFUNC int ggiWmhMove         (ggi_visual_t vis, int x, int y);
GGIWMHAPIFUNC int ggiWmhGetPos       (ggi_visual_t vis, int *x, int *y);
GGIWMHAPIFUNC int ggiWmhResize       (ggi_visual_t vis, int x, int y);
GGIWMHAPIFUNC int ggiWmhGetSize      (ggi_visual_t vis, int *x, int *y);
GGIWMHAPIFUNC int ggiWmhAllowResize  (ggi_visual_t vis, int xmin, int ymin,
				      int xmax,int ymax, int xstep, int ystep);
GGIWMHAPIFUNC int ggiWmhMaximize     (ggi_visual_t vis, int xperc, int yperc);

/* Set the window title
 */
GGIWMHAPIFUNC int ggiWmhSetTitle     (ggi_visual_t vis, const char *title);

/* Move the window in the window stack
 */
#define GGI_WMH_ZO_TOP		0
#define GGI_WMH_ZO_ONE_UP	1
#define GGI_WMH_ZO_ONE_DOWN	2
#define GGI_WMH_ZO_BOTTOM	3

GGIWMHAPIFUNC int ggiWmhZOrder(ggi_visual_t vis, uint32_t command);

/* Icon stuff.
 */
#define GGI_WMH_MAPSTATE_NORMAL		0
#define GGI_WMH_MAPSTATE_ICON		1
#define GGI_WMH_MAPSTATE_WITHDRAWN	2

GGIWMHAPIFUNC int ggiWmhIconify      (ggi_visual_t vis,int icon);
GGIWMHAPIFUNC int ggiWmhMoveIcon     (ggi_visual_t vis,int x,int y);
GGIWMHAPIFUNC int ggiWmhSetIconTitle (ggi_visual_t vis, const char *title);
/* Icon Pixmaps ? */


/* flags */
#define GGIWMHFLAG_WITHDECORATION	0x01
#define GGIWMHFLAG_GRAB_HOTKEYS		0x02
#define GGIWMHFLAG_CATCH_CLOSE		0x04
#define GGIWMHFLAG_CLIPBOARD_CHANGE	0x08

GGIWMHAPIFUNC int ggiWmhSetFlags(ggi_visual_t vis, uint32_t flags);
GGIWMHAPIFUNC uint32_t ggiWmhGetFlags(ggi_visual_t vis);

#define ggiWmhAddFlags(vis,flags) \
		ggiWmhSetFlags((vis), ggiWmhGetFlags((vis)) | (flags))
#define ggiWmhRemoveFlags(vis,flags) \
		ggiWmhSetFlags((vis), ggiWmhGetFlags((vis)) & ~(flags))

/* clipboard */

typedef int (ggiwmh_clipboard_callback)(
	void *user, const char *mime_type, void *data, size_t *size);

#define GGIWMH_CLIPBOARD_ADD (0x01)
#define GGIWMH_CLIPBOARD_GET (0x02)
#define GGIWMH_SELECTION_ADD (0x04)
#define GGIWMH_SELECTION_GET (0x08)
#define GGIWMH_CLIPBOARD_ADD_ALL (GGIWMH_CLIPBOARD_ADD | GGIWMH_SELECTION_ADD)

GGIWMHAPIFUNC int ggiWmhClipboardOpen(ggi_visual_t vis, uint32_t flags);
GGIWMHAPIFUNC int ggiWmhClipboardClose(ggi_visual_t vis);

#define GGIWMH_MIME_TEXT             "text/plain;charset=us-ascii"
#define GGIWMH_MIME_TEXT_UTF8        "text/plain;charset=utf-8"
#define GGIWMH_MIME_TEXT_UTF16       "text/plain;charset=utf-16"
#define GGIWMH_MIME_TEXT_UTF32       "text/plain;charset=utf-32"
#define GGIWMH_MIME_TEXT_ISO_8859_1  "text/plain;charset=iso-8859-1"
#define GGIWMH_MIME_TEXT_ISO_8859_2  "text/plain;charset=iso-8859-2"
#define GGIWMH_MIME_TEXT_ISO_8859_3  "text/plain;charset=iso-8859-3"
#define GGIWMH_MIME_TEXT_ISO_8859_4  "text/plain;charset=iso-8859-4"
#define GGIWMH_MIME_TEXT_ISO_8859_5  "text/plain;charset=iso-8859-5"
#define GGIWMH_MIME_TEXT_ISO_8859_6  "text/plain;charset=iso-8859-6"
#define GGIWMH_MIME_TEXT_ISO_8859_7  "text/plain;charset=iso-8859-7"
#define GGIWMH_MIME_TEXT_ISO_8859_8  "text/plain;charset=iso-8859-8"
#define GGIWMH_MIME_TEXT_ISO_8859_9  "text/plain;charset=iso-8859-9"
#define GGIWMH_MIME_TEXT_ISO_8859_13 "text/plain;charset=iso-8859-13"
#define GGIWMH_MIME_TEXT_ISO_8859_15 "text/plain;charset=iso-8859-15"
#define GGIWMH_MIME_TEXT_WIN_1252    "text/plain;charset=windows-1252"
#define GGIWMH_MIME_HTML             "text/html;charset=us-ascii"
#define GGIWMH_MIME_HTML_UTF8        "text/html;charset=utf-8"
#define GGIWMH_MIME_HTML_UTF16       "text/html;charset=utf-16"
#define GGIWMH_MIME_HTML_UTF32       "text/html;charset=utf-32"
#define GGIWMH_MIME_IMAGE_JPEG       "image/jpeg"
#define GGIWMH_MIME_VIDEO_MPEG       "video/mpeg"

#define GGIWMH_CLIPBOARD_STRLEN ((size_t)-1)

GGIWMHAPIFUNC int ggiWmhClipboardAdd(ggi_visual_t vis,
	const char *mime_type, const void *data, size_t size);
GGIWMHAPIFUNC int ggiWmhClipboardAddCB(ggi_visual_t vis,
	const char *mime_type,
	ggiwmh_clipboard_callback *callback, void *user);
GGIWMHAPIFUNC int ggiWmhClipboardGet(ggi_visual_t vis,
	const char *mime_type, void *data, size_t *size);

struct ggiwmh_clipboard_type_iter {
	struct gg_iter iter;

	/* Placeholder for result */
	char *mime_type;

	/* Internal */
	void *_state;
	void *_ctxt;
};

GGIWMHAPIFUNC int ggiWmhClipboardTypeIter(ggi_visual_t vis,
	struct ggiwmh_clipboard_type_iter *iter);


#if 0
/* desktop */
GGIWMHAPIFUNC int ggiWmhGetDesktopSize(ggi_visual_t vis, int *x, int *y);
#endif

/* These get sent as gii_fromapi_event, if the appropriate events
 * occur in the visual or input.
 */

#define GII_SLI_CODE_WMH_CLOSEREQUEST	0x00001
/* The window manager has requested to close the application.
   No associated data. */

#define GII_SLI_CODE_WMH_FOCUS		0x00002
/* The window manager has notified us that the window of the application
   was granted focus (has_focus=1) or it was withdrawn (has_focus=0).
   Note, that even while we do not have focus, there may be input - e.g.
   from IPC, Drag&Drop, etc. . */
struct gii_sli_data_focus {
	int has_focus;
};

#define GII_SLI_CODE_WMH_CLIPBOARD_DESTROY	(0x00003)
/* Some other application has taken over the clipboard, any resources
   allocated to satisfy clipboard callbacks may be released. */

#define GII_SLI_CODE_WMH_CLIPBOARD_CHANGE	(0x00004)
/* The window manager has detected a clipboard change. */

#define GII_SLI_CODE_WMH_SELECTION_DESTROY	(0x00005)
/* Some other application has taken over the selection, any resources
   allocated to satisfy selection callbacks may be released. */

#define GII_SLI_CODE_WMH_SELECTION_CHANGE	(0x00006)
/* The window manager has detected a selection change. */


__END_DECLS

#endif /* _GGI_WMH_H */
