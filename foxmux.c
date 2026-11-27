/* See LICENSE file for copyright and license details.
 * Layout engine adapted from dwm; X11 management has been removed.
 */
#include <stddef.h>
#include <string.h>
#include "foxmux.h"
#include "config.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define HEIGHT(c) ((c)->h + 2 * (c)->bw)

const Layout foxmux_layouts[] = {
	FOXMUX_LAYOUTS
	{ NULL, NULL }
};

static int
visible(Client *c, unsigned int tags)
{
	return c && (c->tags & tags);
}

static void
resize(Client *c, int x, int y, int w, int h)
{
	Monitor *m = c->mon;
	int gap = MAX(m->gap, 0);

	/* Keep content rectangles valid for tiny viewports and report only content
	 * dimensions to the browser backend; borders are adjacent decoration. */
	x += gap;
	y += gap;
	w -= 2 * gap + 2 * c->bw;
	h -= 2 * gap + 2 * c->bw;
	w = MAX(w, 1);
	h = MAX(h, 1);
	c->x = x;
	c->y = y;
	c->w = w;
	c->h = h;
	if (m->backend.resize)
		m->backend.resize(m->backend.ctx, c->id, x, y, w, h, c->bw);
}

Client *
foxmux_nexttiled(Client *c, unsigned int tags)
{
	for (; c && (c->isfloating || !visible(c, tags)); c = c->next)
		;
	return c;
}

void
foxmux_init(Monitor *m, int x, int y, int w, int h, const FoxmuxBackend *backend)
{
	memset(m, 0, sizeof *m);
	m->x = x;
	m->y = y;
	m->w = MAX(w, 1);
	m->h = MAX(h, 1);
	m->mfact = mfact;
	m->nmaster = nmaster;
	m->gap = gappx;
	m->tagset = 1;
	m->layout = &foxmux_layouts[0];
	if (backend)
		m->backend = *backend;
}

void
foxmux_attach(Monitor *m, Client *c)
{
	if (!m || !c)
		return;
	if (c->bw < 0)
		c->bw = 0;
	c->mon = m;
	if (!c->tags)
		c->tags = m->tagset;
	c->next = m->clients;
	m->clients = c;
	c->snext = m->stack;
	m->stack = c;
	if (!m->sel)
		foxmux_focus(m, c);
}

void
foxmux_detach(Monitor *m, Client *c)
{
	Client **p;
	if (!m || !c)
		return;
	for (p = &m->clients; *p && *p != c; p = &(*p)->next)
		;
	if (*p)
		*p = c->next;
	for (p = &m->stack; *p && *p != c; p = &(*p)->snext)
		;
	if (*p)
		*p = c->snext;
	if (m->sel == c)
		foxmux_focus(m, foxmux_nexttiled(m->stack, m->tagset));
	c->next = c->snext = NULL;
	c->mon = NULL;
}

void
foxmux_focus(Monitor *m, Client *c)
{
	if (!m)
		return;
	if (!visible(c, m->tagset))
		c = foxmux_nexttiled(m->stack, m->tagset);
	m->sel = c;
	if (m->backend.focus)
		m->backend.focus(m->backend.ctx, c ? c->id : NULL);
}

void
foxmux_arrange(Monitor *m)
{
	if (m && m->layout && m->layout->arrange)
		m->layout->arrange(m);
}

void
foxmux_setlayout(Monitor *m, const Layout *layout)
{
	if (!m || !layout)
		return;
	m->layout = layout;
	foxmux_arrange(m);
}

void
foxmux_setmfact(Monitor *m, float delta)
{
	if (!m || m->mfact + delta < 0.05f || m->mfact + delta > 0.95f)
		return;
	m->mfact += delta;
	foxmux_arrange(m);
}

void
foxmux_zoom(Monitor *m)
{
	Client *c, **p;
	if (!m || !m->sel || m->sel->isfloating || m->sel == foxmux_nexttiled(m->clients, m->tagset))
		return;
	c = m->sel;
	for (p = &m->clients; *p && *p != c; p = &(*p)->next)
		;
	if (*p) {
		*p = c->next;
		c->next = m->clients;
		m->clients = c;
	}
	foxmux_arrange(m);
}

void
foxmux_movestack(Monitor *m, int direction)
{
	Client *prev = NULL, *cur, *target = NULL, *targetprev = NULL;
	if (!m || !m->sel || !direction)
		return;
	if (direction > 0) {
		for (cur = m->sel->next, prev = m->sel; cur; prev = cur, cur = cur->next)
			if (!cur->isfloating && visible(cur, m->tagset)) {
				target = cur;
				targetprev = prev;
				break;
			}
		if (!target) return;
		if (targetprev == m->sel) {
			m->sel->next = target->next;
			target->next = m->sel;
			if (m->clients == m->sel) m->clients = target;
		} else {
			Client *selnext = m->sel->next;
			Client **p;
			for (p = &m->clients; *p && *p != m->sel; p = &(*p)->next) ;
			if (*p) *p = selnext;
			m->sel->next = target->next;
			target->next = m->sel;
		}
	} else {
		for (cur = m->clients; cur && cur != m->sel; prev = cur, cur = cur->next)
			if (!cur->isfloating && visible(cur, m->tagset)) {
				target = cur;
				targetprev = prev;
			}
		if (!target) return;
		if (target->next == m->sel) {
			target->next = m->sel->next;
			m->sel->next = target;
			if (targetprev) targetprev->next = m->sel;
			else m->clients = m->sel;
		} else {
			Client **p;
			for (p = &m->clients; *p && *p != m->sel; p = &(*p)->next) ;
			if (*p) *p = m->sel->next;
			if (targetprev) targetprev->next = m->sel;
			else m->clients = m->sel;
			m->sel->next = target;
		}
	}
	foxmux_arrange(m);
}

void
foxmux_view(Monitor *m, unsigned int tags)
{
	if (!m || !(tags & 0xffffffffU))
		return;
	m->tagset = tags;
	foxmux_focus(m, m->sel);
	foxmux_arrange(m);
}

void
foxmux_shiftview(Monitor *m, int direction, unsigned int ntags)
{
	unsigned int mask, shift;
	if (!m || !ntags || ntags > FOXMUX_MAX_TAGS || !direction)
		return;
	mask = ntags == 32 ? ~0U : (1U << ntags) - 1;
	shift = direction > 0 ? (unsigned int)direction % ntags : (unsigned int)(-(long)direction) % ntags;
	if (!shift)
		return;
	if (direction > 0)
		foxmux_view(m, ((m->tagset << shift) | (m->tagset >> (ntags - shift))) & mask);
	else
		foxmux_view(m, ((m->tagset >> shift) | (m->tagset << (ntags - shift))) & mask);
}

void
foxmux_tag(Monitor *m, Client *c, unsigned int tags)
{
	if (!m || !c || !tags)
		return;
	c->tags = tags;
	if (c == m->sel && !visible(c, m->tagset))
		foxmux_focus(m, NULL);
	foxmux_arrange(m);
}

void
tile(Monitor *m)
{
	unsigned int i, n, h, mw, my, ty;
	Client *c;
	for (n = 0, c = foxmux_nexttiled(m->clients, m->tagset); c; c = foxmux_nexttiled(c->next, m->tagset), n++)
		;
	if (!n)
		return;
	mw = n > (unsigned int)MAX(m->nmaster, 0) ? (m->nmaster ? (unsigned int)(m->w * m->mfact) : 0) : (unsigned int)m->w;
	for (i = my = ty = 0, c = foxmux_nexttiled(m->clients, m->tagset); c; c = foxmux_nexttiled(c->next, m->tagset), i++)
		if (i < (unsigned int)MAX(m->nmaster, 0)) {
			h = ((unsigned int)m->h - my) / (MIN(n, (unsigned int)MAX(m->nmaster, 1)) - i);
			resize(c, m->x, m->y + (int)my, (int)mw, (int)h);
			if (my + HEIGHT(c) + 2 * (unsigned int)MAX(m->gap, 0) < (unsigned int)m->h)
				my += HEIGHT(c) + 2 * (unsigned int)MAX(m->gap, 0);
		} else {
			h = ((unsigned int)m->h - ty) / (n - i);
			resize(c, m->x + (int)mw, m->y + (int)ty, m->w - (int)mw, (int)h);
			if (ty + HEIGHT(c) + 2 * (unsigned int)MAX(m->gap, 0) < (unsigned int)m->h)
				ty += HEIGHT(c) + 2 * (unsigned int)MAX(m->gap, 0);
		}
}

void
monocle(Monitor *m)
{
	Client *c;
	for (c = foxmux_nexttiled(m->clients, m->tagset); c; c = foxmux_nexttiled(c->next, m->tagset))
		resize(c, m->x, m->y, m->w, m->h);
}

void
floating(Monitor *m)
{
	Client *c;
	for (c = m->clients; c; c = c->next) {
		if (!visible(c, m->tagset))
			continue;
		if (c->w < 1 || c->h < 1)
			resize(c, m->x, m->y, m->w, m->h);
		else if (m->backend.resize)
			m->backend.resize(m->backend.ctx, c->id, c->x, c->y, c->w, c->h, c->bw);
	}
}

void
tcl(Monitor *m)
{
	Client *c;
	unsigned int n, i;
	int mw, sw, x, y, h, w, left, right;
	for (n = 0, c = foxmux_nexttiled(m->clients, m->tagset); c; c = foxmux_nexttiled(c->next, m->tagset), n++)
		;
	if (!n) return;
	if (n == 1) {
		c = foxmux_nexttiled(m->clients, m->tagset);
		resize(c, m->x, m->y, m->w, m->h);
		return;
	}
	mw = (int)(m->mfact * m->w);
	sw = (m->w - mw) / 2;
	c = foxmux_nexttiled(m->clients, m->tagset);
	if (n == 2) {
		resize(c, m->x, m->y, mw, m->h);
		c = foxmux_nexttiled(c->next, m->tagset);
		resize(c, m->x + mw, m->y, m->w - mw, m->h);
		return;
	}
	resize(c, m->x + sw, m->y, mw, m->h);
	if (--n == 0) return;
	c = foxmux_nexttiled(c->next, m->tagset);
	left = (int)((n + 1) / 2);
	right = (int)(n / 2);
	if (right) {
		x = m->x + mw + sw; y = m->y; h = m->h / right; w = sw;
		for (i = 0; c && i < (unsigned int)right; c = foxmux_nexttiled(c->next, m->tagset), i++) {
			resize(c, x, y, w, h);
			y += h;
		}
	}
	x = m->x; y = m->y; h = m->h / left; w = sw;
	for (i = 0; c; c = foxmux_nexttiled(c->next, m->tagset), i++) {
		resize(c, x, y, w, h);
		y += h;
	}
}

void
horizgrid(Monitor *m)
{
	Client *c;
	unsigned int n, i, ntop, nbottom;
	for (n = 0, c = foxmux_nexttiled(m->clients, m->tagset); c; c = foxmux_nexttiled(c->next, m->tagset), n++)
		;
	if (!n) return;
	if (n == 1) {
		c = foxmux_nexttiled(m->clients, m->tagset);
		resize(c, m->x, m->y, m->w, m->h);
	} else if (n == 2) {
		int w = m->w / 2;
		c = foxmux_nexttiled(m->clients, m->tagset);
		resize(c, m->x, m->y, w, m->h);
		c = foxmux_nexttiled(c->next, m->tagset);
		resize(c, m->x + w, m->y, w, m->h);
	} else {
		ntop = n / 2; nbottom = n - ntop;
		for (i = 0, c = foxmux_nexttiled(m->clients, m->tagset); c; c = foxmux_nexttiled(c->next, m->tagset), i++)
			if (i < ntop)
				resize(c, m->x + (int)(i * m->w / ntop), m->y, m->w / (int)ntop, m->h / 2);
			else
				resize(c, m->x + (int)((i - ntop) * m->w / nbottom), m->y + m->h / 2, m->w / (int)nbottom, m->h - m->h / 2);
	}
}
