/* $Id: init.c,v 1.1 1999/01/12 18:11:55 becka Exp $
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
	DPRINT("changed() called for wmh extension - vis=%p, %i \n",
		vis,whatchanged);

	switch(whatchanged) {
		case GGI_CHG_APILIST:
			{	int temp;
				char api[256],args[256];
				void *err;
				DPRINT("changed() APILIST \n");
				for(temp=0;0==ggiGetAPI(vis,temp,api,args);temp++) {
					strcat(api,"-wmh");
                	                DPRINT("Trying #%d: %s(%s)\n",temp,api,args);
					err=_ggiAddDL(vis, api, args, NULL, GGI_DLTYPE_EXTENSION);
                	                DPRINT("Loaded #%d: %s(%s) : %p\n",temp,api,args,err);
				}
			}
			break;
	}
                                
	return 0;
}

static int _ggi_error(void) { return -1; }

int ggiWmhInit(void)
{
	ggiWmhID=ggiExtensionRegister("GGIWMH",sizeof(wmhext),changed);
	DPRINT("Initialized WMH extension. ID: %i\n",ggiWmhID);

	return ggiWmhID >= 0 ? 0 : -1;
}

int ggiWmhExit(void)
{
	int rc;
	rc=ggiExtensionUnregister(ggiWmhID);
	DPRINT("DeInitailized WMH extension. rc=%i\n", rc);

	return rc;
}

int ggiWmhAttach(ggi_visual_t vis)
{
	int rc;
	rc=ggiExtensionAttach(vis,ggiWmhID);
	DPRINT("Attached Wmh extension to %p. rc=%i\n", vis, rc);

	if (rc==0) {	/* We are actually creating the primary instance. */
		memset(LIBGGI_WMHEXT(vis),0,sizeof(wmhext));
		LIBGGI_WMHEXT(vis)->move=
		LIBGGI_WMHEXT(vis)->resize=
		LIBGGI_WMHEXT(vis)->maximize=
		LIBGGI_WMHEXT(vis)->moveicon=
			(int (*)(ggi_visual *vis,int x,int y)) _ggi_error;
		LIBGGI_WMHEXT(vis)->settitle=
		LIBGGI_WMHEXT(vis)->seticontitle=
			(int (*)(ggi_visual *vis,const char *title)) _ggi_error;
		LIBGGI_WMHEXT(vis)->zorder=
			(int (*)(ggi_visual *vis,enum ordercmd command)) _ggi_error;
		LIBGGI_WMHEXT(vis)->iconify=
			(int (*)(ggi_visual *vis,int onoff)) _ggi_error;
                        
		/* Now fake an "API change" so the right libs get loaded */
		changed(vis,GGI_CHG_APILIST);
	}

	return rc;
}

int ggiWmhDetach(ggi_visual_t vis)
{
	int rc;
	rc=ggiExtensionDetach(vis,ggiWmhID);
	DPRINT("Detached Wmh extension from %p. rc=%i\n", vis, rc);

	return rc;
}

