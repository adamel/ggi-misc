#ifndef _GGI_WMH_INT_H
#define _GGI_WMH_INT_H

#include <ggi/internal/internal.h>
#include "wmh.h"

extern ggi_extid ggiWmhID;

int GGIwmhmove    (ggi_visual *vis,int x,int y);
int GGIwmhresize  (ggi_visual *vis,int x,int y);
int GGIwmhsettitle(ggi_visual *vis,const char *title);
int GGIwmhmaximize(ggi_visual_t vis,int xperc,int yperc);
int GGIwmhzorder  (ggi_visual_t vis,enum ordercmd command);
int GGIwmhiconify (ggi_visual_t vis,int icon);
int GGIwmhmoveicon(ggi_visual_t vis,int x,int y);
int GGIwmhseticontitle(ggi_visual_t vis, const char *title);

typedef struct wmh_ext {
	int (*move)    (ggi_visual *vis,int x,int y);
	int (*resize)  (ggi_visual *vis,int x,int y);
	int (*settitle)(ggi_visual *vis,const char *title);
	int (*maximize)(ggi_visual_t vis,int xperc,int yperc);
	int (*zorder)  (ggi_visual_t vis,enum ordercmd command);
	int (*iconify) (ggi_visual_t vis,int icon);
	int (*moveicon)(ggi_visual_t vis,int x,int y);
	int (*seticontitle)(ggi_visual_t vis, const char *title);
	void *private;
}	wmhext;

#define LIBGGI_WMHEXT(vis) ((wmhext *)LIBGGI_EXT(vis,ggiWmhID))

#endif /* _GGI_WMH_INT_H */
