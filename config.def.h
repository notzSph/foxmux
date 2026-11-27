/* See LICENSE file for copyright and license details. */

/* Compile-time defaults for the backend-neutral layout engine. */
static const float mfact = 0.55f;
static const int nmaster = 1;
static const int gappx = 2;
static const int borderpx = 1;

/* Keep this list ordered as desired for the build's layout selector. */
#define FOXMUX_LAYOUTS \
	{ "[]=", tile }, \
	{ "><>", floating }, \
	{ "[M]", monocle }, \
	{ "|||", tcl }, \
	{ "###", horizgrid },
