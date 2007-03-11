/* $Id: init.c,v 1.40 2007/03/11 16:11:11 cegger Exp $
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
#include <ggi/ggi_ext.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */



/* The libggiwmh API */


static ggfunc_api_op_init ggiwmh_init;
static ggfunc_api_op_exit ggiwmh_exit;
static ggfunc_api_op_attach ggiwmh_attach;
static ggfunc_api_op_detach ggiwmh_detach;
/* static ggfunc_api_op_getenv ggiwmh_getenv; */
static ggfunc_api_op_plug ggiwmh_plug;
static ggfunc_api_op_unplug ggiwmh_unplug;

static struct gg_api_ops ggiwmh_ops = {
	ggiwmh_init,
	ggiwmh_exit,
	ggiwmh_attach,
	ggiwmh_detach,
	NULL, /* ggiwmh_getenv, */
	ggiwmh_plug,
	ggiwmh_unplug
};

static struct gg_api ggiwmh = GG_API_INIT("ggiwmh", 1, 0, &ggiwmh_ops);

struct gg_api * libggiwmh = &ggiwmh;

/* Static variables */

#ifdef HAVE_CONFFILE
static char      _Wmhconfstub[512]=WMHCONFDIR;
static char     *_Wmhconfdir=_Wmhconfstub+WMHTAGLEN;
#else
extern const char const *_ggiwmhbuiltinconf[];
#endif

static struct gg_observer *observer;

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
	priv->move		= (wmhfunc_move *) dummyfunc;
	priv->resize		= (wmhfunc_resize *) dummyfunc;
	priv->getpos		= (wmhfunc_getpos *) dummyfunc;
	priv->getsize		= (wmhfunc_getsize *) dummyfunc;
	priv->maximize		= (wmhfunc_maximize *) dummyfunc;
	priv->moveicon		= (wmhfunc_moveicon *) dummyfunc;
	priv->settitle		= (wmhfunc_settitle *) dummyfunc;
	priv->seticontitle	= (wmhfunc_seticontitle *) dummyfunc;
	priv->zorder		= (wmhfunc_zorder *) dummyfunc;
	priv->iconify		= (wmhfunc_iconify *) dummyfunc;
	priv->allowresize	= (wmhfunc_allowresize *) dummyfunc;
	priv->setflags		= (wmhfunc_setflags *) dummyfunc;
}	/* clearfuncs */


static int changed(struct ggi_visual *vis,int whatchanged)
{
	DPRINT("changed(%p, %i) called for wmh extension\n",
		  vis, whatchanged);

	switch(whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
		wmhpriv *priv = LIBGGI_WMHEXT(vis);

		DPRINT("changed() APILIST \n");

		if (priv->mod) {
			ggClosePlugin(priv->mod);
			priv->mod = NULL;
		}

		clearfuncs(LIBGGI_WMHEXT(vis));

		for(i=0; ggiGetAPI(vis->instance.stem, i, api, args) == 0; i++) {
			ggstrlcat(api,"-wmh", sizeof(api));
			DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

			priv->mod = ggPlugModule(libggiwmh,
						 vis->instance.stem,
						 api,
						 args,
						 NULL);

			if (priv->mod)
				break;
		}
	}
	break;
	}	/* switch */


	return 0;
}	/* changed */

static void
_wmh_attach_finalize(struct gg_stem *stem)
{
	struct ggi_visual *vis = GGI_VISUAL(stem);

	DPRINT_CORE("attach_finalize %p\n", stem);

	/* We are actually creating the primary instance. */
	memset(LIBGGI_WMHEXT(vis), 0, sizeof(wmhpriv));

	/* Now fake an "API change" so the right libs get loaded */
	changed(vis, GGI_CHG_APILIST);
}

static int
ggiwmh_attach(struct gg_api *api, struct gg_stem *stem)
{
	struct ggi_visual *vis;
	int rc;

	GGIWMH_PRIV(stem) = calloc(1, sizeof(wmhpriv));
	if (!GGIWMH_PRIV(stem))
		return GGI_ENOMEM;

	rc = ggiAttach(stem);
	if (rc < 0) {
		free(GGIWMH_PRIV(stem));
		GGIWMH_PRIV(stem) = NULL;
		return rc;
	}

	vis = GGI_VISUAL(stem);

	if (!vis)
		/* defer until visual is opened */
		return 0;

	_wmh_attach_finalize(stem);

	return 0;
}

static void
_wmh_detach_prepare(struct gg_stem *stem)
{
	struct ggi_visual *vis = GGI_VISUAL(stem);
	wmhpriv *priv;

	DPRINT_CORE("_wmh_detach_prepare %p\n", stem);

	if (!vis)
		return;

	priv = LIBGGI_WMHEXT(vis);

	if (!priv)
		return;

	if (priv->mod) {
		ggClosePlugin(priv->mod);
		priv->mod = NULL;
	}
}

static void
ggiwmh_detach(struct gg_api *api, struct gg_stem *stem)
{
	DPRINT_CORE("_ggiwmhDetach(%p, %p)\n", api, stem);
	_wmh_detach_prepare(stem);
	free(GGIWMH_PRIV(stem));
	GGIWMH_PRIV(stem) = NULL;
	ggiDetach(stem);
}


static int
observe_visuals(void *arg, uint32_t flag, void *data)
{
	struct ggi_visual *vis = data;

	if (!STEM_HAS_API(vis->instance.stem, libggiwmh))
		return 0;

	switch (flag) {
	case GGI_OBSERVE_VISUAL_OPENED:
		_wmh_attach_finalize(vis->instance.stem);
		break;

	case GGI_OBSERVE_VISUAL_CLOSED:
		_wmh_detach_prepare(vis->instance.stem);
		break;

	case GGI_OBSERVE_VISUAL_APILIST:
		changed(vis, flag);
		break;
	}

	return 0;
}


static int
ggiwmh_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
	struct wmh_module *wmh_mod = (struct wmh_module *)instance->module;

	DPRINT_CORE("_ggiwmhCloseModule(%p)\n", wmh_mod);

	if(wmh_mod->flags & WMH_MODFLAG_CLOSING) {
		DPRINT_CORE("! module is already being closed.\n");
		return GGI_EBUSY;
	}

	/* forbid further registration on this module */
	wmh_mod->flags |= WMH_MODFLAG_CLOSING;

	/* notify the observers */
#if 0
	ggBroadcast(api->channel, WMH_OBSERVE_MODULE_CLOSED, wmh_mod);
	ggBroadcast(wmh_mod->module.channel, WMH_OBSERVE_MODULE_CLOSED, wmh_mod);
#endif

	if(wmh_mod->ops.close)
		wmh_mod->ops.close(wmh_mod);

	ggDelChannel(wmh_mod->instance.channel);
	wmh_mod->instance.channel = NULL;

	/* free the module */
	free(wmh_mod);

	return GGI_OK;
}


static int
ggiwmh_plug(struct gg_api *api, struct gg_module *_module,
	    struct gg_stem *stem, 
	    const char *argstr, void *argptr,
	    struct gg_instance **res)
{
	struct wmh_module *wmh_mod;
	wmhfunc_mod_init *mod_init;

	if((wmh_mod = calloc(1, sizeof(*wmh_mod))) == NULL) {
		DPRINT_CORE("! calloc failed\n");
		return GGI_ENOMEM;
	}

	wmh_mod->flags = WMH_MODFLAG_OPENING;
	wmh_mod->instance.module->api = api;
	wmh_mod->instance.stem = stem;
	if(!(wmh_mod->instance.channel = ggNewChannel(wmh_mod, NULL))) {
		DPRINT_CORE("! could not alloc channel\n");
		free(wmh_mod);
		return GGI_ENOMEM;
	}

	mod_init = (wmhfunc_mod_init *)((uintptr_t)spec->init);
	if(mod_init(wmh_mod, name, spec->argstr, spec->argptr) < 0) {
		DPRINT_CORE("! init failed\n");
		/*
		  if init failed, close must not be called,
		  so we set it to NULL.further more, we need to
		  bypass ggCloseModule because the scope will be
		  deleted by ggOpenModule. Technically, the module
		  is not opened until ggOpenModule returns, so
		  it cannot be closed by ggCloseModule.
		*/
		wmh_mod->ops.close = NULL;
		_ggiwmhCloseModule(libggiwmh, (struct gg_instance *)wmh_mod);
		return GGI_EUNKNOWN;
	}

	DPRINT_CORE("- module attached: \"%s:%s\",%p\n",
		    spec->name, spec->argstr, spec->argptr);

	wmh_mod->flags &= ~WMH_MODFLAG_OPENING;

	/* notify the observers */
#if 0
	ggBroadcast(api->channel, WMH_OBSERVE_MODULE_OPENED, wmh_mod);
	ggBroadcast(GG_STEM_API_CHANNEL(spec->stem, api),
	    WMH_OBSERVE_MODULE_OPENED, wmh_mod);
#endif

	spec->result = (struct gg_module*)wmh_mod;

	return GGI_OK;
}


void _ggiwmhInitBuiltins(void);
void _ggiwmhExitBuiltins(void);


/* Initialize the extension
 */
int ggiWmhInit(void)
{
	return ggInitAPI(libggiwmh);
}


static int
ggiwmh_init(struct gg_api *api)
{
	int err;
	const char *str;
#ifdef HAVE_CONFFILE
	const char *confdir;
	char *conffile;
#endif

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

	err = ggLoadConfig(conffile, &api->config);
	if (err != GGI_OK)
		fprintf(stderr,"LibGGIWMH: couldn't open %s.\n",
			conffile);
	free(conffile);
#else /* HAVE_CONFFILE */
	do {
		char arrayconf[40];
		snprintf(arrayconf, sizeof(arrayconf),
			"array@%p", (const void *)_ggiwmhbuiltinconf);
		err = ggLoadConfig(arrayconf, &api->config);
		if (err != GGI_OK) {
			fprintf(stderr, "LibGGIWMH: fatal error - "
					"could not load builtin config\n");
			goto err1;
		}
	} while (0);
#endif /* HAVE_CONFFILE */

	ggiInit();
	observer = ggObserve(libggi->channel, observe_visuals, NULL);

	_ggiwmhInitBuiltins();

	return GGI_OK;


#ifndef HAVE_CONFFILE
err1:
	ggFreeConfig(api->config);	
	api->config = NULL;
#else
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
ggiwmh_exit(struct gg_api *api)
{
	_ggiwmhExitBuiltins();
	
	ggDelObserver(observer);
	ggiExit();
	ggFreeConfig(api->config);
	api->config = NULL;

	return;
}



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
