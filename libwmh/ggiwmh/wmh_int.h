#ifndef _GGI_WMH_INT_H
#define _GGI_WMH_INT_H

#include <ggi/internal/internal.h>
#include "wmh.h"

extern ggi_extid ggiWmhID;

int GGIwmhmove    (ggi_visual *vis,int x,int y);
int GGIwmhresize  (ggi_visual *vis,int x,int y);
int GGIwmhsettitle(ggi_visual *vis,const char *title);

typedef struct wmh_ext {
	int (*move)    (ggi_visual *vis,int x,int y);
	int (*resize)  (ggi_visual *vis,int x,int y);
	int (*settitle)(ggi_visual *vis,const char *title);
	void *private;
}	wmhext;

#define LIBGGI_WMHEXT(vis) ((wmhext *)LIBGGI_EXT(vis,ggiWmhID))

#endif /* _GGI_WMH_INT_H */
