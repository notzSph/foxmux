/* See LICENSE file for copyright and license details. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "foxmux.h"
#include "config.h"

typedef struct {
	int calls;
	int x, y, w, h, bw;
	char id[64];
	char focus[64];
} Mock;

static void
mockresize(void *ctx, const char *id, int x, int y, int w, int h, int bw)
{
	Mock *mock = ctx;
	mock->calls++;
	mock->x = x; mock->y = y; mock->w = w; mock->h = h; mock->bw = bw;
	strncpy(mock->id, id, sizeof mock->id - 1);
}

static void
mockfocus(void *ctx, const char *id)
{
	Mock *mock = ctx;
	strncpy(mock->focus, id ? id : "", sizeof mock->focus - 1);
}

static void
initclient(Client *c, const char *id, unsigned int tags)
{
	memset(c, 0, sizeof *c);
	strncpy(c->id, id, sizeof c->id - 1);
	c->tags = tags;
	c->bw = borderpx;
}

static void
check_no_overlap(Client *clients, unsigned int n)
{
	unsigned int i, j;
	for (i = 0; i < n; i++)
		for (j = i + 1; j < n; j++) {
			int aw = clients[i].w + 2 * clients[i].bw;
			int ah = clients[i].h + 2 * clients[i].bw;
			int bw = clients[j].w + 2 * clients[j].bw;
			int bh = clients[j].h + 2 * clients[j].bw;
			if (!(clients[i].x + aw <= clients[j].x || clients[j].x + bw <= clients[i].x ||
			      clients[i].y + ah <= clients[j].y || clients[j].y + bh <= clients[i].y))
				fprintf(stderr, "overlap %s [%d,%d %dx%d] %s [%d,%d %dx%d]\n", clients[i].id, clients[i].x, clients[i].y, clients[i].w, clients[i].h, clients[j].id, clients[j].x, clients[j].y, clients[j].w, clients[j].h);
			assert(clients[i].x + aw <= clients[j].x || clients[j].x + bw <= clients[i].x ||
			       clients[i].y + ah <= clients[j].y || clients[j].y + bh <= clients[i].y);
		}
}

static void
check_layout(const Layout *layout, unsigned int n)
{
	Monitor m;
	Mock mock = {0};
	FoxmuxBackend backend = { mockresize, mockfocus, &mock };
	Client clients[6];
	char id[16];
	unsigned int i;
	foxmux_init(&m, 17, 23, 997, 613, &backend);
	m.layout = layout;
	for (i = 0; i < n; i++) {
		snprintf(id, sizeof id, "tab%u", i);
		initclient(&clients[i], id, 1);
		foxmux_attach(&m, &clients[i]);
	}
	mock.calls = 0;
	foxmux_arrange(&m);
	if (mock.calls != (int)n)
		fprintf(stderr, "layout %s, clients %u: %d geometry callbacks\n", layout->symbol, n, mock.calls);
	assert(mock.calls == (int)n);
	for (i = 0; i < n; i++) {
		assert(clients[i].w > 0 && clients[i].h > 0);
		assert(clients[i].x >= m.x + m.gap);
		assert(clients[i].y >= m.y + m.gap);
		assert(clients[i].x + clients[i].w + 2 * clients[i].bw <= m.x + m.w);
		assert(clients[i].y + clients[i].h + 2 * clients[i].bw <= m.y + m.h);
	}
	if (n > 1 && layout->arrange != monocle && layout->arrange != floating)
		check_no_overlap(clients, n);
}

static void
check_viewport(int width, int height)
{
	const Layout *layout;
	for (layout = foxmux_layouts; layout->symbol; layout++) {
		Monitor m;
	Mock mock = {0};
	FoxmuxBackend backend = { mockresize, mockfocus, &mock };
	Client clients[4];
	char id[16];
	int i;
	foxmux_init(&m, 5, 7, width, height, &backend);
	m.layout = layout;
	for (i = 0; i < 4; i++) {
		snprintf(id, sizeof id, "vp%d", i);
		initclient(&clients[i], id, 1);
		foxmux_attach(&m, &clients[i]);
	}
	foxmux_arrange(&m);
	for (i = 0; i < 4; i++) {
		assert(clients[i].w > 0 && clients[i].h > 0);
		assert(clients[i].x + clients[i].w + 2 * clients[i].bw <= m.x + m.w);
		assert(clients[i].y + clients[i].h + 2 * clients[i].bw <= m.y + m.h);
	}
	if (layout->arrange != monocle && layout->arrange != floating)
		check_no_overlap(clients, 4);
	}
}

static void
test_geometry(void)
{
	const Layout *layout;
	unsigned int n;
	for (layout = foxmux_layouts; layout->symbol; layout++)
		for (n = 0; n <= 5; n++)
			check_layout(layout, n);
	check_viewport(640, 480);
	check_viewport(1280, 720);
	{
		Monitor m;
		Mock mock = {0};
		FoxmuxBackend backend = { mockresize, mockfocus, &mock };
		Client c;
		foxmux_init(&m, 0, 0, 2, 2, &backend);
		m.gap = 20;
		initclient(&c, "tiny", 1);
		foxmux_attach(&m, &c);
		foxmux_setlayout(&m, &foxmux_layouts[1]);
		assert(c.w == 1 && c.h == 1);
	}
}

static void
test_state(void)
{
	Monitor m;
	Mock mock = {0};
	FoxmuxBackend backend = { mockresize, mockfocus, &mock };
	Client a, b, c, d;
	foxmux_init(&m, 0, 0, 800, 600, &backend);
	initclient(&a, "a", 1); initclient(&b, "b", 1);
	initclient(&c, "c", 2); initclient(&d, "d", 1);
	foxmux_attach(&m, &a); foxmux_attach(&m, &b);
	foxmux_attach(&m, &c); foxmux_attach(&m, &d);
	assert(m.sel == &a);
	assert(!strcmp(mock.focus, "a"));
	foxmux_focus(&m, &b);
	assert(m.sel == &b && !strcmp(mock.focus, "b"));
	foxmux_view(&m, 2);
	assert(m.sel == &c && !strcmp(mock.focus, "c"));
	foxmux_view(&m, 1);
	foxmux_tag(&m, &b, 2);
	assert(foxmux_nexttiled(m.clients, m.tagset) == &d);
	foxmux_tag(&m, &b, 1);
	foxmux_focus(&m, &d);
	foxmux_zoom(&m);
	assert(m.clients == &d);
	foxmux_movestack(&m, 1);
	assert(m.clients == &c && c.next == &b && b.next == &d);
	foxmux_movestack(&m, -1);
	assert(m.clients == &c && c.next == &d && d.next == &b);
	foxmux_setmfact(&m, 0.1f);
	assert(m.mfact > 0.64f && m.mfact < 0.66f);
	foxmux_setmfact(&m, 1.0f);
	assert(m.mfact < 0.66f);
	foxmux_shiftview(&m, 1, 9);
	assert(m.tagset == 2);
	foxmux_detach(&m, &c);
	assert(c.mon == NULL && c.next == NULL && c.snext == NULL);
	foxmux_setlayout(&m, &foxmux_layouts[3]);
	assert(m.layout == &foxmux_layouts[3]);
}

static void
test_master_sizing(void)
{
	Monitor m;
	Mock mock = {0};
	FoxmuxBackend backend = { mockresize, mockfocus, &mock };
	Client a, b;
	foxmux_init(&m, 0, 0, 1000, 600, &backend);
	initclient(&a, "master", 1); initclient(&b, "stack", 1);
	foxmux_attach(&m, &a); foxmux_attach(&m, &b);
	foxmux_arrange(&m);
	assert(b.w == (int)(1000 * m.mfact) - 2 * m.gap - 2 * b.bw);
	{
		int oldw = b.w;
		foxmux_setmfact(&m, 0.1f);
		assert(b.w > oldw);
	}
}

int
main(void)
{
	test_geometry();
	test_state();
	test_master_sizing();
	puts("foxmux core tests passed");
	return 0;
}
