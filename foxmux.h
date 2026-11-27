/* See LICENSE file for copyright and license details. */
#ifndef FOXMUX_H
#define FOXMUX_H

#define FOXMUX_MAX_TAGS 32

typedef struct Client Client;
typedef struct Monitor Monitor;
typedef struct Layout Layout;
typedef struct FoxmuxBackend FoxmuxBackend;

struct Client {
	char id[64];
	int x, y, w, h;
	int bw;
	unsigned int tags;
	int isfloating;
	Client *next;
	Client *snext;
	Monitor *mon;
};

struct FoxmuxBackend {
	void (*resize)(void *ctx, const char *id, int x, int y, int w, int h, int bw);
	void (*focus)(void *ctx, const char *id);
	void *ctx;
};

struct Layout {
	const char *symbol;
	void (*arrange)(Monitor *);
};

struct Monitor {
	float mfact;
	int nmaster;
	int x, y, w, h;
	int gap;
	unsigned int tagset;
	Client *clients;
	Client *stack;
	Client *sel;
	const Layout *layout;
	FoxmuxBackend backend;
};

extern const Layout foxmux_layouts[];

void foxmux_init(Monitor *m, int x, int y, int w, int h, const FoxmuxBackend *backend);
void foxmux_attach(Monitor *m, Client *c);
void foxmux_detach(Monitor *m, Client *c);
void foxmux_focus(Monitor *m, Client *c);
void foxmux_arrange(Monitor *m);
void foxmux_setlayout(Monitor *m, const Layout *layout);
void foxmux_setmfact(Monitor *m, float delta);
void foxmux_zoom(Monitor *m);
void foxmux_movestack(Monitor *m, int direction);
void foxmux_view(Monitor *m, unsigned int tags);
void foxmux_shiftview(Monitor *m, int direction, unsigned int ntags);
void foxmux_tag(Monitor *m, Client *c, unsigned int tags);
Client *foxmux_nexttiled(Client *c, unsigned int tags);

void tile(Monitor *m);
void floating(Monitor *m);
void monocle(Monitor *m);
void tcl(Monitor *m);
void horizgrid(Monitor *m);

#endif
