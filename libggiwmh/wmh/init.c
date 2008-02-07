/* $Id: init.c,v 1.58 2008/01/10 00:19:57 cegger Exp $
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
#include <ggi/errors.h>
#include <ggi/internal/wmh.h>
#include <ggi/internal/wmh_debug.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */


/*
  
TODO

- There is currently no reason for ggPlugModule(libggwmh, ...) to be
  called outside of wmh internals.  Do we want to enforce this with a
  state var and assertions?

*/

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
static int
dummyfunc(void)
{
	return GGI_ENOFUNC;
}

static struct wmh_ops wmh_noop = {
	(wmhfunc_move *) dummyfunc,
	(wmhfunc_resize *) dummyfunc,
	(wmhfunc_getpos *) dummyfunc,
	(wmhfunc_getsize *) dummyfunc,
	(wmhfunc_settitle *) dummyfunc,
	(wmhfunc_maximize *) dummyfunc,
	(wmhfunc_zorder *) dummyfunc,
	(wmhfunc_iconify *) dummyfunc,
	(wmhfunc_moveicon *) dummyfunc,
	(wmhfunc_seticontitle *) dummyfunc,
	(wmhfunc_allowresize *) dummyfunc,
	(wmhfunc_setflags *) dummyfunc,
	(wmhfunc_clipopen *) dummyfunc,
	(wmhfunc_clipclose *) dummyfunc,
	(wmhfunc_clipadd *) dummyfunc,
	(wmhfunc_clipaddcb *) dummyfunc,
	(wmhfunc_clipget *) dummyfunc
};


static int
_wmh_reconfigure(struct wmh_context *ctxt)
{
	int i;
	char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
	struct gg_stem *stem;
	struct gg_plugin *self;

	DPRINT_CORE("_wmh_reconfigure ctxt=%p\n", ctxt);
	
	stem = ctxt->plugin.stem;

	if (ctxt->plugin.module) {
		/* we already have an implementation */
		DPRINT("Closing current implementation: %s\n",
		       ctxt->plugin.module->name);
		ggClosePlugin(&ctxt->plugin);
	}
	
	for(i = 0; ggiGetAPI(stem, i, api, args) == 0; i++) {
		ggstrlcat(api, "-wmh", sizeof(api));
		DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);
		
		self = ggPlugModule(libggiwmh, stem, api, args, NULL);
		if(self) {
			LIB_ASSERT(self == &ctxt->plugin, "plugin mismatch");
			return GGI_OK;
		}
	}
	
	DPRINT_CORE("! _wmh_reconfigure ctxt=%p FAILED!\n", ctxt);
	return GGI_ENOFUNC;
}

static int
_wmh_setup_for_ggi_visual(struct wmh_context *ctxt, struct ggi_visual *vis)
{
	DPRINT_CORE("_wmh_setup_for_ggi_visual ctxt=%p vis=%p\n", ctxt, vis);
	LIB_ASSERT(ctxt != NULL, "NULL context\n");
	LIB_ASSERT(vis != NULL, "NULL visual\n");
	LIB_ASSERT(ctxt->vis == NULL, "wmh context already bound to a visual\n");
	ctxt->vis = vis;
	return GGI_OK;
}

static int
ggiwmh_attach(struct gg_api *api, struct gg_stem *stem)
{
	struct gg_api *_api;
	struct wmh_context *ctxt;
	
	WMH_PRIV(stem) = ctxt = calloc(1, sizeof(*ctxt));
	if (!ctxt)
		return GGI_ENOMEM;

	/*
	 * We are not really a plugin yet, until we are plugged to an
	 * implementation.
	 */

	ctxt->plugin.channel = ggNewChannel(ctxt, NULL);
	ctxt->plugin.stem = stem;
	ctxt->ops = &wmh_noop;
	wmh_INIT_CLIP_TYPES(ctxt);
	
	/*
	 * XXX Should libggiwmh not attach ggi itself, but it
	 * should just react on ggi attachment and mode changes.
	 */
#if 0
	rc = ggiAttach(stem);
	if (rc < 0) {
		ggDelChannel(ctxt->plugin.channel);
		WMH_PRIV(stem) = NULL;	
		free(ctxt);
		return rc;
	}
#endif
	
	_api = ggGetAPIByName("ggi");
	if(_api != NULL && STEM_HAS_API(stem, _api) &&
	   GGI_VISUAL(stem) != NULL)
	{
		/*
		 * Libggi is already attached when libggiwmh was attached.
		 * If the visual is already opened, we must (re)open the
		 * wmh implementation.
		 */
		DPRINT("GGI already attached and opened\n");
		/* XXX what if that fails? do we report it? */
		_wmh_setup_for_ggi_visual(ctxt, GGI_VISUAL(stem));
		_wmh_reconfigure(ctxt);
	}
	
	return GGI_OK;
}


static void
_wmh_tear_down_ggi_visual(struct wmh_context *ctxt, struct ggi_visual *vis)
{
	
	DPRINT_CORE("_wmh_tear_down_ggi_visual ctxt=%p vis=%p\n", ctxt, vis);
	
	LIB_ASSERT(ctxt != NULL, "NULL window\n");
	LIB_ASSERT(ctxt->vis == vis, "wrong visual\n");

	if (vis == NULL)
		return;
	
	if (ctxt->plugin.module)
		ggClosePlugin(&ctxt->plugin);

	ctxt->vis = NULL;
}


static void
ggiwmh_detach(struct gg_api *api, struct gg_stem *stem)
{
	struct wmh_context *ctxt;
	
	DPRINT_CORE("ggiwmh_detach(%p, %p)\n", api, stem);
	
	ctxt = WMH_CONTEXT(stem);
	
	if(ctxt->vis)
		_wmh_tear_down_ggi_visual(ctxt, ctxt->vis);
			
	free(ctxt);
	
	WMH_PRIV(stem) = NULL;
}


static int
_wmh_observe_visual(void *arg, uint32_t msg, void *data)
{
	struct wmh_context *ctxt;
	struct ggi_visual *vis;
	
	ctxt = arg;
	
	switch (msg) {

	case GGI_OBSERVE_VISUAL_OPENED:
		DPRINT("_wmh_observe_visual: visual opened\n");
		vis = data;
		_wmh_setup_for_ggi_visual(ctxt, vis);
		_wmh_reconfigure(ctxt);
		break;
		
	case GGI_OBSERVE_VISUAL_CLOSED:
		DPRINT("_wmh_observe_visual: visual closed %p\n", data);
		vis = data;
		_wmh_tear_down_ggi_visual(ctxt, vis);
		break;

	case GGI_OBSERVE_VISUAL_APILIST:
		DPRINT("_wmh_observe_visual: visual apilist change\n");
		_wmh_reconfigure(ctxt);
		break;
	}
	return GGI_OK;
}


static int
_wmh_observe_libggi(void *arg, uint32_t msg, void *data)
{
	struct gg_message_api_stem *apistem;
	struct ggi_visual *vis;

	switch (msg) {
	case GG_MESSAGE_API_ATTACH:
		apistem = data;
		/*
		 * apistem->api is necessarily libggi, since the observer
		 * was registered on libggi->channel
		 */
		DPRINT("_wmh_observe_libggi: \"%s\" attached to stem %p\n",
		       apistem->api->name,
		       apistem->stem);
		if (STEM_HAS_API(apistem->stem, libggiwmh)) {
			_wmh_setup_for_ggi_visual(WMH_CONTEXT(apistem->stem),
						  GGI_VISUAL(apistem->stem));
			_wmh_reconfigure(WMH_CONTEXT(apistem->stem));
		}
		break;
		
	case GG_MESSAGE_API_DETACH:
		apistem = data;
		DPRINT("_wmh_observe_libggi: \"%s\" detached from stem %p\n",
		       apistem->api->name,
		       apistem->stem);
		if (STEM_HAS_API(apistem->stem, libggiwmh)) {
			_wmh_tear_down_ggi_visual(WMH_CONTEXT(apistem->stem),
						  GGI_VISUAL(apistem->stem));
		}
		break;
		
	case GG_MESSAGE_API_EXIT:
		/* We don't care because we must have been detached already */
		break;

	case GGI_OBSERVE_VISUAL_OPENED:
	case GGI_OBSERVE_VISUAL_CLOSED:
	case GGI_OBSERVE_VISUAL_APILIST:
		/*
		 * XXX Should these messages really be posted to this
		 * channel?  I think not; clarify this in libggi. For
		 * now, we do as if the observer was installed on the
		 * ggi attachement.
		 */
		vis = data;
		if (STEM_HAS_API(vis->instance.stem, libggiwmh))
			_wmh_observe_visual(WMH_CONTEXT(vis->instance.stem),
					    msg,
					    vis);
		break;
	}

	return GGI_OK;
}


static int
ggiwmh_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
	struct wmh_context *ctxt;	
	struct wmh_module_context *module;

	DPRINT_CORE("ggiwmh_unplug(%p)\n", plugin);

	LIB_ASSERT(plugin->module->klass == WMH_MODULE_CONTEXT, "bad module!");
	module = (struct wmh_module_context *)plugin->module;

	ctxt = (struct wmh_context *)plugin;

	if(ctxt->flags & WMH_CONTEXTFLAG_CLOSING) {
		DPRINT_CORE("! plugin is already being closed.\n");
		return GGI_EBUSY;
	}

	/* forbid further registration on this module */
	ctxt->flags |= WMH_CONTEXTFLAG_CLOSING;
	
	if(module->exit)
		module->exit(ctxt);

	ctxt->ops = &wmh_noop;
	ctxt->plugin.module = NULL;
	
	return GGI_OK;
}


static int
ggiwmh_plug(struct gg_api *api, struct gg_module *_module,
	    struct gg_stem *stem, 
	    const char *argstr,
	    void *argptr,
	    struct gg_instance **res)
{
	struct wmh_module_context *module;
	struct wmh_context *ctxt;
	int err;

	LIB_ASSERT(_module->klass == WMH_MODULE_CONTEXT, "already plugged!");
	module = (struct wmh_module_context *)_module;
	
	ctxt = WMH_CONTEXT(stem);
	
	LIB_ASSERT(ctxt->plugin.module == NULL, "already plugged!");
	
	ctxt->plugin.module = _module;
	if ((err = module->init(ctxt, _module->name, argstr, argptr)) < 0) {
		DPRINT_CORE("! init failed\n");
		ctxt->ops = &wmh_noop;
		ctxt->plugin.module = NULL;
		return err;
	}
	*res = &ctxt->plugin;
	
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
	free(conffile);
	if (err != GGI_OK) {
		fprintf(stderr,"LibGGIWMH: couldn't open %s.\n",
			conffile);
		goto err0;
	}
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
	observer = ggObserve(libggi->channel, _wmh_observe_libggi, NULL);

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
