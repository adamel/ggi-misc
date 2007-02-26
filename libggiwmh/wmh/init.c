/* $Id: init.c,v 1.25 2007/02/23 23:38:23 cegger Exp $
******************************************************************************

   Wmh extension initialization.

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

#include <stdio.h>
#include <string.h>

#include "config.h"
#include <ggi/internal/wmh.h>
#include <ggi/internal/wmh_debug.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */



/* The libggiwmh API */
static int _ggiwmhInit(struct gg_api *);
static struct gg_api _libggiwmh = GG_API("ggiwmh", GG_VERSION(1,0,0,0),
					_ggiwmhInit);
/* Exported variables */
struct gg_api *libggiwmh = &_libggiwmh;

/* Global variables */
void		*_WmhConfigHandle = NULL;

/* Static variables */

static int 	 _WmhLibIsUp=0;
#ifdef HAVE_CONFFILE
static char      _Wmhconfstub[512]=WMHCONFDIR;
static char     *_Wmhconfdir=_Wmhconfstub+WMHTAGLEN;
#else
extern const char const *_ggibuiltinconf[];
#endif

static struct gg_observer *observer;

/* Extension ID. Defaulting to -1 should make segfault on abuse more likely...
 */
ggi_extid _WmhID = -1;

#define SUBLIB_PREFIX  "WMHdl_"


#ifdef PIC
/* Dynamic version */
#define CONF_OFFSET (0)
#define CONF_SIZE (strlen(confdir) + 1 + strlen(WMHCONFFILE) + 1)
#define CONF_FORMAT "%s/%s"
#else /* PIC */
/* Static version, with a config stub to disable dynamic modules */
#define CONF_STUB ".set ignore-dynamic-modules\n.require "
#define CONF_OFFSET (40)
#define CONF_SIZE (CONF_OFFSET + strlen(CONF_STUB) + \
		   strlen(confdir) + 1 + strlen(WMHCONFFILE) + 2)
#define CONF_FORMAT CONF_STUB "%s/%s\n"
#endif /* PIC */


/* 
 * Returns the directory where global config files are kept
 */

const char *ggiWmhGetConfDir(void)
{
#ifdef HAVE_CONFFILE
#if defined(__WIN32__) && !defined(__CYGWIN__)
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GGI_CONFDIR");
	if (envdir) return envdir;
#endif
	return _Wmhconfdir;
#else /* HAVE_CONFFILE */
	return NULL;
#endif /* HAVE_CONFFILE */
}


/* Dummy function which returns GGI_ENOFUNC
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	return GGI_ENOFUNC;
}	/* dummyfunc */

/*-* Reset all function pointers to dummyfunc */
static void clearfuncs(wmhpriv *priv)
{
	priv->move		= (ggiwmhfunc_move *) dummyfunc;
	priv->resize		= (ggiwmhfunc_resize *) dummyfunc;
	priv->getpos		= (ggiwmhfunc_getpos *) dummyfunc;
	priv->getsize		= (ggiwmhfunc_getsize *) dummyfunc;
	priv->maximize		= (ggiwmhfunc_maximize *) dummyfunc;
	priv->moveicon		= (ggiwmhfunc_moveicon *) dummyfunc;
	priv->settitle		= (ggiwmhfunc_settitle *) dummyfunc;
	priv->seticontitle	= (ggiwmhfunc_seticontitle *) dummyfunc;
	priv->zorder		= (ggiwmhfunc_zorder *) dummyfunc;
	priv->iconify		= (ggiwmhfunc_iconify *) dummyfunc;
	priv->allowresize	= (ggiwmhfunc_allowresize *) dummyfunc;
	priv->setflags		= (ggiwmhfunc_setflags *) dummyfunc;
}	/* clearfuncs */


static int changed(struct ggi_visual *vis,int whatchanged)
{
	DPRINT("changed(%p, %i) called for wmh extension\n",
		  vis, whatchanged);

	switch(whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		ggi_dlhandle *lib;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];

		DPRINT("changed() APILIST \n");

		clearfuncs(LIBGGI_WMHEXT(vis));

		for(i=0; ggiGetAPI(vis->stem, i, api, args) == 0; i++) {
			ggstrlcat(api,"-wmh", sizeof(api));
			DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

			lib = ggiExtensionLoadDL(vis->stem, _WmhConfigHandle,
						api, args, NULL, SUBLIB_PREFIX);
			if (lib != NULL) break;
		}

	}
	break;
	}	/* switch */


	return 0;
}	/* changed */

static int
_wmh_attach_finalize(struct gg_stem *stem)
{
	struct ggi_visual *vis = GGI_VISUAL(stem);
	int rc = ggiExtensionAttach(stem, _WmhID);
	if (rc < 0) {
		DPRINT_CORE("Failed to attach myself to this visual.\n");
		return rc;
	}	/* if */

	DPRINT_CORE("attach_finalize %p\n", stem);
	if (rc != 0) return rc;

	/* We are actually creating the primary instance. */
	memset(LIBGGI_WMHEXT(vis), 0, sizeof(wmhpriv));

	/* Now fake an "API change" so the right libs get loaded */
	changed(vis, GGI_CHG_APILIST);

	return rc;
}

static int
_wmh_detach_prepare(struct gg_stem *stem)
{
	DPRINT_CORE("detach_prepare %p\n", stem);
	return ggiExtensionDetach(stem, _WmhID);
}

static int
_ggiwmhAttach(struct gg_api *api, struct gg_stem *stem)
{
	struct ggi_visual *vis;
	int rc;

	rc = ggiAttach(stem);
	if (rc < 0)
		return rc;

	vis = GGI_VISUAL(stem);

	if (!vis)
		/* defer until visual is opened */
		return 0;

	rc = _wmh_attach_finalize(stem);

	if (rc < 0) {
		ggiDetach(stem);
		return rc;
	}

	return 0;
}

static void
_ggiwmhDetach(struct gg_api *api, struct gg_stem *stem)
{
	struct ggi_visual *vis = GGI_VISUAL(stem);

	if (vis)
		_wmh_detach_prepare(stem);

	ggiDetach(stem);
}


static int
observe_visuals(void *arg, uint32_t flag, void *data)
{
	struct ggi_visual *vis = data;

	DPRINT_CORE("visual %p %s\n", vis, flag ? "closed" : "opened");
	if (!STEM_HAS_API(vis->stem, libggiwmh))
		return 0;

	switch (flag) {
	case GGI_OBSERVE_VISUAL_OPENED:
		/* Should finalize once for each deferred attach... */
		_wmh_attach_finalize(vis->stem);
		break;

	case GGI_OBSERVE_VISUAL_CLOSED:
		while (_wmh_detach_prepare(vis->stem) > 0);
		break;
	}

	return 0;
}


void _ggiwmhInitBuiltins(void);
void _ggiwmhExitBuiltins(void);


/* Initialize the extension
 */
int ggiWmhInit(void)
{
	return ggInitAPI(libggiwmh);
}

static void _ggiwmhExit(struct gg_api *api);

static int
_ggiwmhInit(struct gg_api *api)
{
	int err;
	const char *str;
#ifdef HAVE_CONFFILE
	const char *confdir;
	char *conffile;
#endif

	api->ops.exit = _ggiwmhExit;
	api->ops.attach = _ggiwmhAttach;
	api->ops.detach = _ggiwmhDetach;
/*
	api->ops.open = _ggiwmhOpenModule;
	api->ops.close = _ggiwmhCloseModule;
	api->ops.env = _ggiwmhGetEnv;
	api->ops.publisher = _ggiwmhGetPublisher;
	api->ops.dump = _ggiwmhDump;
*/

	_WmhLibIsUp++;
	if (_WmhLibIsUp > 1) return 0; /* Initialize only at first call. */
	
	str = getenv("WMH_DEBUGSYNC");
        if (str != NULL) {
                _wmhDebug |= DEBUG_SYNC;
        }
	
        str = getenv("WMH_DEBUG");
        if (str != NULL) {
                _wmhDebug |= atoi(str) & DEBUG_ALL;
                DPRINT_CORE("%s Debugging=%d\n",
                            DEBUG_ISSYNC ? "sync" : "async",
                            _wmhDebug);
        }
	
#ifdef HAVE_CONFFILE
	confdir = ggiWmhGetConfDir();
	/* two extra bytes needed. One for the slash and one for the
	 * terminator (\0)
	 */
	conffile = malloc(CONF_SIZE);
	if (!conffile) {
		fprintf(stderr, "LibGGIWMH: unable to allocate memory for config filename.\n");
		err = GGI_ENOMEM;
		goto err0;
	}
#ifndef PIC
	snprintf(conffile, CONF_OFFSET, "string@%p", conffile + CONF_OFFSET);
#endif
	snprintf(conffile + CONF_OFFSET, CONF_SIZE - CONF_OFFSET,
		CONF_FORMAT, confdir, WMHCONFFILE);

	err = ggLoadConfig(conffile, &_WmhConfigHandle);
	if (err != GGI_OK)
		fprintf(stderr,"LibGGIWMH: couldn't open %s.\n",
			conffile);
	free(conffile);
#else /* HAVE_CONFFILE */
	do {
		char arrayconf[40];
		snprintf(arrayconf, sizeof(arrayconf),
			"array@%p", (const void *)_ggibuiltinconf);
		err = ggLoadConfig(arrayconf, &_WmhConfigHandle);
		if (err != GGI_OK) {
			fprintf(stderr, "LibGGIWMH: fatal error - "
					"could not load builtin config\n");
			goto err1;
		}
	} while (0);
#endif /* HAVE_CONFFILE */

	ggiInit();
	observer = ggObserve(libggi->channel, observe_visuals, NULL);

	_WmhID = ggiExtensionRegister("WMH", sizeof(wmhpriv), changed);
	if (_WmhID < 0) {
		fprintf(stderr,
			"LibWMH: failed to register as extension.\n");
		err = GGI_ENODEVICE;
		goto err1;
	}

	_ggiwmhInitBuiltins();

	return GGI_OK;


err1:
	_WmhLibIsUp--;
	ggFreeConfig(_WmhConfigHandle);	
	_WmhConfigHandle = NULL;
#ifdef HAVE_CONFFILE
err0:
#endif
	return err;
}

int ggiWmhExit(void)
{
	return ggExitAPI(libggiwmh);
}

/* Deinitialize the extension
 */
static void
_ggiwmhExit(struct gg_api *api)
{
	int rc;
    
	if (!_WmhLibIsUp) return;

	if (_WmhLibIsUp > 1) {
		/* Exit only at last call */
		_WmhLibIsUp--;
		return;
	}	/* if */

	_ggiwmhExitBuiltins();
	
	rc = ggiExtensionUnregister(_WmhID);
	ggDelObserver(observer);
	ggiExit();
	ggFreeConfig(_WmhConfigHandle);
	_WmhConfigHandle = NULL;

	_WmhLibIsUp = 0;

	return;
}	/* ggiWmhExit */



/* Attach the extension to a visual
 */
int ggiWmhAttach(struct gg_stem *stem)
{
	return ggAttach(libggiwmh, stem);
}	/* ggiWmhAttach */


/* Detach the extension from a visual
 */
int ggiWmhDetach(struct gg_stem *stem)
{
	return ggDetach(libggiwmh, stem);
}	/* ggiWmhDetach */
