/* $Id: init.c,v 1.22 2007/03/19 17:28:27 cegger Exp $
   ******************************************************************************

   LIBGCP: extension initialization.

   Copyright (C) 2000-2001 Christoph Egger	[Christoph_Egger@t-online.de]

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
#include <ggi/internal/gcp.h>
#include <ggi/internal/gcp_debug.h>

#include <ggi/gg.h> /* We use LibGG to manage config files */
#include <ggi/internal/gg_replace.h>	/* for snprintf() */

/* the libggigcp API */

static ggfunc_api_op_init ggigcp_init;
static ggfunc_api_op_exit ggigcp_exit;
static ggfunc_api_op_attach ggigcp_attach;
static ggfunc_api_op_detach ggigcp_detach;
/* static ggfunc_api_op_getenv ggigcp_getenv; */
static ggfunc_api_op_plug ggigcp_plug;
static ggfunc_api_op_unplug ggigcp_unplug;

static struct gg_api_ops ggigcp_ops = {
	ggigcp_init,
	ggigcp_exit,
	ggigcp_attach,
	ggigcp_detach,
	NULL, /* ggigcp_getenv, */
	ggigcp_plug,
	ggigcp_unplug
};

static struct gg_api ggigcp = GG_API_INIT("ggigcp", 1, 0, &ggigcp_ops);

struct gg_api *libggigcp = &ggigcp;

/* Static variables */

#ifdef HAVE_CONFFILE
static char      _gcpconfstub[512] = GCPCONFDIR;
static char     *_gcpconfdir       = _gcpconfstub+GCPTAGLEN;
#else
extern const char const *_ggigcpbuiltinconf[];
#endif

static struct gg_observer *observer;

#define SUBLIB_PREFIX	"GCPdl_"


#ifdef PIC
/* Dynamic version */
#define CONF_OFFSET (0)
#define CONF_SIZE (strlen(confdir) + 1 + strlen(GCPCONFFILE) + 1)
#define CONF_FORMAT "%s/%s"
#else /* PIC */
/* Static version, with a config stub to disable dynamic modules */
#define CONF_STUB ".set ignore-dynamic-module\n.require "
#define CONF_OFFSET (40)
#define CONF_SIZE (CONF_OFFSET + strlen(CONF_STUB) + \
		   strlen(confdir) + 1 + strlen(GCPCONFFILE) + 2)
#define CONF_FORMAT CONF_STUB "%s/%s\n"
#endif	/* PIC */


/* 
 * Returns the directory where global config files are kept
 */

const char *gcpGetConfDir(void)
{
#ifdef HAVE_CONFFILE
#if defined(__WIN32__) && !defined(__CYGWIN__)
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GGI_CONFDIR");
	if (envdir) return envdir;
#endif
	return _gcpconfdir;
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

static struct gcp_context_ops gcp_noop = {
	/* Color palette manipulation
	 */

	/* RGBA */
	(gcpfunc_MapRGBAColor *)dummyfunc,
	(gcpfunc_UnmapRGBAPixel *)dummyfunc,

	(gcpfunc_PackRGBAColors *)dummyfunc,
	(gcpfunc_UnpackRGBAPixels *)dummyfunc,
	(gcpfunc_GetRGBAPalette *)dummyfunc,
	(gcpfunc_SetRGBAPalette *)dummyfunc,


	/* YUV */
	(gcpfunc_MapYUVColor *)dummyfunc,
	(gcpfunc_UnmapYUVPixel *)dummyfunc,

	(gcpfunc_PackYUVColors *)dummyfunc,
	(gcpfunc_UnpackYUVPixels *)dummyfunc,

	(gcpfunc_GetYUVPalette *)dummyfunc,
	(gcpfunc_SetYUVPalette *)dummyfunc,


	/* CMYK */
	(gcpfunc_MapCMYKColor *)dummyfunc,
	(gcpfunc_UnmapCMYKPixel *)dummyfunc,

	(gcpfunc_PackCMYKColors *)dummyfunc,
	(gcpfunc_UnpackCMYKPixels *)dummyfunc,

	(gcpfunc_GetCMYKPalette *)dummyfunc,
	(gcpfunc_SetCMYKPalette *)dummyfunc,


	/* HSV */
	(gcpfunc_MapHSVColor *)dummyfunc,
	(gcpfunc_UnmapHSVPixel *)dummyfunc,

	(gcpfunc_PackHSVColors *)dummyfunc,
	(gcpfunc_UnpackHSVPixels *)dummyfunc,

	(gcpfunc_GetHSVPalette *)dummyfunc,
	(gcpfunc_SetHSVPalette *)dummyfunc,

	/* Kodak PhotoCD */
	(gcpfunc_MapYCCColor *)dummyfunc,
	(gcpfunc_UnmapYCCPixel *)dummyfunc,

	(gcpfunc_PackYCCColors *)dummyfunc,
	(gcpfunc_UnpackYCCPixels *)dummyfunc,

	(gcpfunc_GetYCCPalette *)dummyfunc,
	(gcpfunc_SetYCCPalette *)dummyfunc,


	/* Gamma map manipulation
	 */

	/* RGBA */
	(gcpfunc_GetRGBAGamma *)dummyfunc,
	(gcpfunc_SetRGBAGamma *)dummyfunc,

	(gcpfunc_GetRGBAGammaMap *)dummyfunc,
	(gcpfunc_SetRGBAGammaMap *)dummyfunc,


	/* YUV */
	(gcpfunc_GetYUVGamma *)dummyfunc,
	(gcpfunc_SetYUVGamma *)dummyfunc,

	(gcpfunc_GetYUVGammaMap *)dummyfunc,
	(gcpfunc_SetYUVGammaMap *)dummyfunc,


	/* CMYK */
	(gcpfunc_GetCMYKGamma *)dummyfunc,
	(gcpfunc_SetCMYKGamma *)dummyfunc,

	(gcpfunc_GetCMYKGammaMap *)dummyfunc,
	(gcpfunc_SetCMYKGammaMap *)dummyfunc, 


	/* HSV */
	(gcpfunc_GetHSVGamma *)dummyfunc,
	(gcpfunc_SetHSVGamma *)dummyfunc, 

	(gcpfunc_GetHSVGammaMap *)dummyfunc,
	(gcpfunc_SetHSVGammaMap *)dummyfunc, 


	/* Kodak PhotoCD */
	(gcpfunc_GetYCCGamma *)dummyfunc, 
	(gcpfunc_SetYCCGamma *)dummyfunc, 

	(gcpfunc_GetYCCGammaMap *)dummyfunc, 
	(gcpfunc_SetYCCGammaMap *)dummyfunc, 



	/* Blending manipulation
	 */

	/* Color blending */
	(gcpfunc_BlendColor *)dummyfunc, 


	/* Luminance manipulation
	 */

	(gcpfunc_GetLuminance *)dummyfunc, 


	/* Lightness manipulation
	 */

	(gcpfunc_SetIntensity *)dummyfunc, 
	(gcpfunc_GetIntensity *)dummyfunc, 
};


#if 0
/* This function is called by LibGGI when the API-list changes */
static int changed(ggi_visual_t vis, int whatchanged)
{
	DPRINT("changed(%p, 0x%x) of LibGCP called\n",
		vis, whatchanged);

	switch (whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		ggi_dlhandle *lib;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];

		clearfuncs(LIBGGI_GCPEXT(vis));

		for (i = 0; ggiGetAPI(vis, i, api, args) == 0; i++) {
			ggstrlcat(api,"-gcp", sizeof(api));
			DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

			lib = ggiExtensionLoadDL(vis, _gcpConfigHandle,
					api, args, NULL, SUBLIB_PREFIX);
			if (lib != NULL) break;
		}	/* for */
		}
		break;
	}	/* switch */

	return 0;
}	/* changed */
#endif

static int reopen(struct gcp_context *ctxt)
{
        int i;
        char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
        struct gg_stem *stem;
        struct gg_plugin *self;

        stem = ctxt->plugin.stem;
        
        if (ctxt->plugin.module) {
                /* we already have an implementation */
                ggClosePlugin(&ctxt->plugin);
        }
        
        for(i=0; ggiGetAPI(stem, i, api, args)==0; i++) {
                ggstrlcat(api, "-gcp", sizeof(api));
                DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);
                
                self = ggPlugModule(libggigcp, stem, api, args, NULL);
                if (self) {
                        LIB_ASSERT(self == &ctxt->plugin, "plugin mismatch");
                        break;
                }
        }
        /* couldn't find a working implementation */
        return GGI_ENOFUNC;
}

static void
_gcp_attach_finalize(struct gg_stem *stem)
{
	struct gcp_context *ctxt = GCP_CONTEXT(stem);

	DPRINT_CORE("attach_finalize %p\n", stem);

	ctxt->vis = GGI_VISUAL(stem);

	reopen(ctxt);
}

static int
ggigcp_attach(struct gg_api *api, struct gg_stem *stem)
{
	struct ggi_visual *vis;
	struct gcp_context *ctxt;
	int rc;

	GCP_PRIV(stem) = ctxt = calloc(1, sizeof(*ctxt));
	if (!ctxt)
		return GGI_ENOMEM;

	/*
	 * We are not really a plugin yet, until we are plugged to an
	 * implementation.
	 */

	ctxt->plugin.channel = ggNewChannel(ctxt, NULL);
	ctxt->plugin.stem = stem;
	ctxt->ops = &gcp_noop;

	/*
         * XXX is it necessary?  do we really want to depend on ggi
         * now?  We could just observe and react to ggi
         * addition/deletion.
         */
        rc = ggiAttach(stem);
        if (rc < 0) {
		ggDelChannel(ctxt->plugin.channel);
		GCP_PRIV(stem) = NULL;
		free(ctxt);
		return rc;
	}

	vis = GGI_VISUAL(stem);

	if (!vis) {
		/* defer until visual is opened */
		return 0;
	}

	_gcp_attach_finalize(stem);

	return 0;
}


static void
_gcp_detach_prepare(struct gg_stem *stem)
{
	struct ggi_visual *vis;
	struct gcp_context *ctxt;

	DPRINT_CORE("_gcp_detach_prepare %p\n", stem);

	vis = GGI_VISUAL(stem);
	ctxt = GCP_CONTEXT(stem);

	if (!vis)
		return;

	if (!ctxt)
		return;

	if (ctxt->plugin.module) {
		ggClosePlugin(&ctxt->plugin);
	}
}

static void
ggigcp_detach(struct gg_api *api, struct gg_stem *stem)
{
	struct gcp_context *ctxt;

	DPRINT_CORE("ggigcp_detach(%p, %p)\nA", api, stem);

	ctxt = GCP_CONTEXT(stem);
	_gcp_detach_prepare(stem);

	free(ctxt);

	GCP_PRIV(stem) = NULL;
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
			msg->api->name, msg->stem);
		if (STEM_HAS_API(msg->stem, libggigcp)) {
			_gcp_attach_finalize(msg->stem);
		}
		break;

	case GG_MESSAGE_API_DETACH:
		msg = data;
		DPRINT("API \"%s\" detached from stem %p\n",
			msg->api->name, msg->stem);
		if (STEM_HAS_API(msg->stem, libggigcp)) {
			_gcp_detach_prepare(msg->stem);
		}
		break;

	case GG_MESSAGE_API_EXIT:
		/* We don't care because we must have been detach already */
		break;

		/*
		 * Should these messgages really be posted to this channel?
		 * XXX clarify this in libggi.
		 */

	case GGI_OBSERVE_VISUAL_OPENED:
		DPRINT("visual opened\n");
		vis = data;
		if (STEM_HAS_API(vis->instance.stem, libggigcp)) {
			_gcp_attach_finalize(vis->instance.stem);
		}
		break;

	case GGI_OBSERVE_VISUAL_CLOSED:
		DPRINT("visual closed\n");
		vis = data;
		if (STEM_HAS_API(vis->instance.stem, libggigcp)) {
			_gcp_detach_prepare(vis->instance.stem);
		}
		break;

	case GGI_OBSERVE_VISUAL_APILIST:
		DPRINT("visual apilist change\n");
		vis = data;
		if (STEM_HAS_API(vis->instance.stem, libggigcp)) {
			reopen(GCP_CONTEXT(vis->instance.stem));
		}
		break;
	}

	return 0;
}


static int
ggigcp_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
	struct gcp_context *ctxt;
	struct gcp_module_context *module;

	DPRINT_CORE("ggigcp_unplug(%p)\n", plugin);

	LIB_ASSERT(plugin->module->class == GCP_MODULE_CONTEXT, "bad module!");
	module = (struct gcp_module_context *)plugin->module;

	ctxt = (struct gcp_context *)plugin;

	if (ctxt->flags & GCP_CONTEXTFLAG_CLOSING) {
		DPRINT_CORE("! plugin is already being closed.\n");
		return GGI_EBUSY;
	}

	/* forbid further registration on this module */
	ctxt->flags |= GCP_CONTEXTFLAG_CLOSING;

	if (module->exit)
		module->exit(ctxt);

	ctxt->ops = &gcp_noop;
	ctxt->plugin.module = NULL;

	return GGI_OK;
}


static int
ggigcp_plug(struct gg_api *api, struct gg_module *_module,
		struct gg_stem *stem,
		const char *argstr,
		void *argptr,
		struct gg_instance **res)
{
	struct gcp_module_context *module;
	struct gcp_context *ctxt;
	int err;

	LIB_ASSERT(_module->class == GCP_MODULE_CONTEXT, "already plugged!");
	module = (struct gcp_module_context *)_module;

	ctxt = GCP_CONTEXT(stem);

	LIB_ASSERT(ctxt->plugin.module == NULL, "already plugged!");

	ctxt->plugin.module = _module;
	err = module->init(ctxt, _module->name, argstr, argptr);
	if (err < 0) {
		DPRINT_CORE("! init failed\n");
		ctxt->ops = &gcp_noop;
		ctxt->plugin.module = NULL;
		return err;
	}
	*res = &ctxt->plugin;

	return GGI_OK;
}


void _ggigcpInitBuiltins(void);
void _ggigcpExitBuiltins(void);


/* Initialize the extension
 */
int gcpInit(void)
{
	return ggInitAPI(libggigcp);
}

static int
ggigcp_init(struct gg_api *api)
{
	int err;
	const char *str;
#ifdef HAVE_CONFFILE
	const char *confdir;
	char *conffile;
#endif

	str = getenv("GCP_DEBUGSYNC");
        if (str != NULL) {
                _gcpDebug |= DEBUG_SYNC;
        }
	
        str = getenv("GCP_DEBUG");
        if (str != NULL) {
                _gcpDebug |= atoi(str) & DEBUG_ALL;
                DPRINT_CORE("%s Debugging=%d\n",
                            DEBUG_ISSYNC ? "sync" : "async",
                            _gcpDebug);
        }
	
#ifdef HAVE_CONFFILE
	confdir = gcpGetConfDir();
	/* two extra bytes needed. One for the slash and one for the
	 * terminator (\0)
	 */
	conffile = malloc(CONF_SIZE);
	if (!conffile) {
		fprintf(stderr, "LibGGIGCP: unable to allocate memory for config filename.\n");
		err = GGI_ENOMEM;
		goto err0;
	}
#ifndef PIC
	snprintf(conffile, CONF_OFFSET, "string@%p", conffile + CONF_OFFSET);
#endif
	snprintf(conffile + CONF_OFFSET, CONF_SIZE - CONF_OFFSET,
		CONF_FORMAT, confdir, GCPCONFFILE);

	err = ggLoadConfig(conffile, &api->config);
	free(conffile);
	if (err != GGI_OK) {
		fprintf(stderr,"LibGCP: couldn't open %s\n",
			conffile);
		goto err0;
	}
#else /* HAVE_CONFFILE */
	do {
		char arrayconf[40];
		snprintf(arrayconf, sizeof(arrayconf),
			"array@%p", (const void *)_ggigcpbuiltinconf);
		err = ggLoadConfig(arrayconf, &api->config);
		if (err != GGI_OK) {
			fprintf(stderr, "LibGGIGCP: fatal error - "
				"could not load builtin config\n");
			goto err1;
		}
	} while (0);
#endif /* HAVE_CONFFILE */

	ggiInit();
	observer = ggObserve(libggi->channel, observe_visuals, NULL);

	_ggigcpInitBuiltins();

	return GGI_OK;

#ifndef HAVE_CONFFILE
err1:
	ggFreeConfig(api->config);
	api->config = NULL;
#else
err0:
#endif
	return err;
}	/* gcpInit */


/* Deinitialize the extension
 */
int gcpExit(void)
{
	return ggExitAPI(libggigcp);
}

static void
ggigcp_exit(struct gg_api *api)
{
	_ggigcpExitBuiltins();

	ggDelObserver(observer);
	ggiExit();
	ggFreeConfig(api->config);
	api->config = NULL;

	return;
}


/* Attach the extension to a visual
 */
int gcpAttach(struct gg_stem *stem)
{
	return ggAttach(libggigcp, stem);
}


/* Detach the extension from a visual
 */
int gcpDetach(struct gg_stem *stem)
{
	return ggDetach(libggigcp, stem);
}
