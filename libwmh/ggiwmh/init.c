/* $Id: init.c,v 1.2 1999/01/12 20:06:30 becka Exp $
******************************************************************************

   Wmh extension initialization.

   Copyright (C) 1999 Andreas Beck - becka@ggi-project.org
  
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

#include "wmh_int.h"

/* Extension ID. Defaulting to -1 should make segfault on abuse more likely ... */
ggi_extid ggiWmhID=-1;

static int changed(ggi_visual_t vis,int whatchanged)
{
	switch(whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		char api[256],args[256];
		for(i=0; ggiGetAPI(vis, i, api, args) == 0; i++) {
			strcat(api,"-wmh");
			_ggiAddDL(vis, api, args, NULL, GGI_DLTYPE_EXTENSION);
		}
	}
	break;
	}
                                
	return 0;
}

static int _ggi_error(void) { return -1; }

int ggiWmhInit(void)
{
	ggiWmhID = ggiExtensionRegister("GGIWMH", sizeof(wmhext), changed);

	return ggiWmhID >= 0 ? 0 : -1;
}

int ggiWmhExit(void)
{
	return ggiExtensionUnregister(ggiWmhID);
}

int ggiWmhAttach(ggi_visual_t vis)
{
	int rc;

	rc = ggiExtensionAttach(vis,ggiWmhID);
	if (rc == 0) {	/* We are actually creating the primary instance. */
		memset(LIBGGI_WMHEXT(vis),0,sizeof(wmhext));
		LIBGGI_WMHEXT(vis)->move=
		LIBGGI_WMHEXT(vis)->resize=
		LIBGGI_WMHEXT(vis)->maximize=
		LIBGGI_WMHEXT(vis)->moveicon=
			(void *) _ggi_error;
		LIBGGI_WMHEXT(vis)->settitle=
		LIBGGI_WMHEXT(vis)->seticontitle=
			(void *) _ggi_error;
		LIBGGI_WMHEXT(vis)->zorder=
			(void *) _ggi_error;
		LIBGGI_WMHEXT(vis)->iconify=
			(void *) _ggi_error;
                        
		/* Now fake an "API change" so the right libs get loaded */
		changed(vis, GGI_CHG_APILIST);
	}

	return rc;
}

int ggiWmhDetach(ggi_visual_t vis)
{
	return ggiExtensionDetach(vis, ggiWmhID);
}

