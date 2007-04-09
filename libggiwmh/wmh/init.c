/* $Id: init.c,v 1.44 2007/03/13 21:31:31 soyt Exp $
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
#include <ggi/ggi_ext.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */


/*
  
TODO

- Refine the observation mechanisms.

- Reconsider the ggiAttach part. I think we do not need this here.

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
static int
dummyfunc(void)
{
	return GGI_ENOFUNC;
}

static struct wmh_window_ops wmh_noop = {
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
};

/*
 * XXX this will need to be reworked.
 */
#if 0
static int changed(struct ggi_visual *vis, int whatchanged)
{
	struct gg_stem *stem;
	struct wmh_window *win;
	struct gg_plugin *self;
	
	DPRINT("changed(%p, %i) called for wmh extension\n", vis, whatchanged);

	stem = vis->instance.stem;
	win = WMH_WINDOW(stem);
	LIB_ASSERT(win->vis == vis, "visual mismatch");
	
	switch(whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];

		DPRINT("changed() APILIST \n");

		if (win->plugin.module) {
			/* we already have an implementation */
			ggClosePlugin(&win->plugin);
		}

		for(i=0; ggiGetAPI(vis->instance.stem, i, api, args)==0; i++) {
			ggstrlcat(api,"-wmh", sizeof(api));
			DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

			self = ggPlugModule(libggiwmh, stem, api, args, NULL);
			if(self) {
				LIB_ASSERT(self == &win->plugin,
					   "plugin mismatch");
				break;
			}
		}
	}
	break;
	}	/* switch */

	return 0;
}	/* changed */
#endif

static int reopen(struct wmh_window *win) {
	int i;
	char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
	struct gg_stem *stem;
	struct gg_plugin *self;

	stem = win->plugin.stem;
	
	if (win->plugin.module) {
		/* we already have an implementation */
		ggClosePlugin(&win->plugin);
	}
	
	for(i=0; ggiGetAPI(stem, i, api, args)==0; i++) {
		ggstrlcat(api, "-wmh", sizeof(api));
		DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);
		
		self = ggPlugModule(libggiwmh, stem, api, args, NULL);
		if(self) {
			LIB_ASSERT(self == &win->plugin, "plugin mismatch");
			break;
		}
	}
	/* couldn't find a working implementation */
	return GGI_ENOFUNC;
}

static void
_wmh_attach_finalize(struct gg_stem *stem)
{
	struct wmh_window *win = WMH_WINDOW(stem);
	
	DPRINT_CORE("attach_finalize %p\n", stem);
	
	win->vis = GGI_VISUAL(stem);
	
	reopen(win);
}

static int
ggiwmh_attach(struct gg_api *api, struct gg_stem *stem)
{
	struct ggi_visual *vis;
	struct wmh_window *win;
	int rc;
	
	WMH_PRIV(stem) = win = calloc(1, sizeof(*win));
	if (!win)
		return GGI_ENOMEM;

	/*
	 * We are not really a plugin yet, until we are plugged to an
	 * implementation.
	 */

	win->plugin.channel = ggNewChannel(win, NULL);
	win->plugin.stem = stem;
	win->ops = &wmh_noop;
	
	/*
	 * XXX is it necessary?  do we really want to depend on ggi
	 * now?  We could just observe and react to ggi
	 * addition/deletion.
	 */
	rc = ggiAttach(stem);
	if (rc < 0) {
		ggDelChannel(win->plugin.channel);
		WMH_PRIV(stem) = NULL;	
		free(win);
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
	struct ggi_visual *vis;
	struct wmh_window *win;
	
	DPRINT_CORE("_wmh_detach_prepare %p\n", stem);

	vis = GGI_VISUAL(stem);
	win = WMH_WINDOW(stem);

	if (!vis)
		return;
	
	if (!win)
		return;

	if (win->plugin.module) {
		ggClosePlugin(&win->plugin);
	}
}


static void
ggiwmh_detach(struct gg_api *api, struct gg_stem *stem)
{
	struct wmh_window *win;
	
	DPRINT_CORE("_ggiwmhDetach(%p, %p)\n", api, stem);
	
	win = WMH_WINDOW(stem);
	_wmh_detach_prepare(stem);
	
	free(win);
	
	WMH_PRIV(stem) = NULL;
	ggiDetach(stem);
}


static int
observe_visuals(void *arg, uint32_t flag, void *data)
{
	struct gg_message_api_stem *msg;
	struct ggi_visual *vis;
	
	switch (flag) {
	case GG_MESSAGE_API_ATTACH:
		msg = data;
		/*
		 * msg->api is necessarily libggi, since the observer
		 * was registered on libggi->channel
		 */
		DPRINT("API \"%s\" attached to stem %p\n",
		       msg->api->name,
		       msg->stem);
		if (STEM_HAS_API(msg->stem, libggiwmh)) {
			_wmh_attach_finalize(msg->stem);
		}
		break;
		
	case GG_MESSAGE_API_DETACH:
		msg = data;
		DPRINT("API \"%s\" detached from stem %p\n",
		       msg->api->name,
		       msg->stem);
		if (STEM_HAS_API(msg->stem, libggiwmh)) {
			_wmh_detach_prepare(msg->stem);
		}
		break;
		
	case GG_MESSAGE_API_EXIT:
		/* We don't care because we must have been detached already */
		break;
		
		/*
		 * Should these messages really be posted to this channel ?
		 * XXX clarify thi sin libggi.
		 */
		
	case GGI_OBSERVE_VISUAL_OPENED:
		DPRINT("visual opened\n");
		vis = data;
		if (STEM_HAS_API(vis->instance.stem, libggiwmh)) {
			_wmh_attach_finalize(vis->instance.stem);
		}
		break;
	case GGI_OBSERVE_VISUAL_CLOSED:
		DPRINT("visual closed\n");
		vis = data;
		if (STEM_HAS_API(vis->instance.stem, libggiwmh)) {
			_wmh_detach_prepare(vis->instance.stem);
		}
		break;
	case GGI_OBSERVE_VISUAL_APILIST:
		DPRINT("visual apilist change\n");
		vis = data;
		if (STEM_HAS_API(vis->instance.stem, libggiwmh)) {
			reopen(WMH_WINDOW(vis->instance.stem));
		}
		break;
	}
	
	return 0;
}


static int
ggiwmh_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
	struct wmh_window *win;	
	struct wmh_module_window *module;

	DPRINT_CORE("ggiwmh_unplug(%p)\n", plugin);

	LIB_ASSERT(plugin->module->class == WMH_MODULE_WINDOW, "bad module!");
	module = (struct wmh_module_window *)plugin->module;

	win = (struct wmh_window *)plugin;

	if(win->flags & WMH_WINDOWFLAG_CLOSING) {
		DPRINT_CORE("! plugin is already being closed.\n");
		return GGI_EBUSY;
	}

	/* forbid further registration on this module */
	win->flags |= WMH_WINDOWFLAG_CLOSING;
	
	if(module->exit)
		module->exit(win);

	win->ops = &wmh_noop;
	win->plugin.module = NULL;
	
	return GGI_OK;
}


static int
ggiwmh_plug(struct gg_api *api, struct gg_module *_module,
	    struct gg_stem *stem, 
	    const char *argstr,
	    void *argptr,
	    struct gg_instance **res)
{
	struct wmh_module_window *module;
	struct wmh_window *win;
	int err;

	LIB_ASSERT(_module->class == WMH_MODULE_WINDOW, "bad module!");
	module = (struct wmh_module_window *)_module;
	
	win = WMH_WINDOW(stem);
	
	LIB_ASSERT(win->plugin.module == NULL, "already plugged!");
	
	win->plugin.module = _module;
	if ((err = module->init(win, _module->name, argstr, argptr)) < 0) {
		DPRINT_CORE("! init failed\n");
		win->ops = &wmh_noop;
		win->plugin.module = NULL;
		return err;
	}
	*res = &win->plugin;
	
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
