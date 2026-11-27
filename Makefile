# foxmux - backend-neutral Firefox tab layout engine
# See LICENSE file for copyright and license details.

include config.mk

SRC = foxmux.c
OBJ = ${SRC:.c=.o}

all: libfoxmux.a

.c.o:
	${CC} -c ${CFLAGS} $<

${OBJ}: config.h foxmux.h config.mk

config.h:
	cp config.def.h $@

libfoxmux.a: ${OBJ}
	${AR} rcs $@ ${OBJ}

test: test-foxmux
	./test-foxmux

test-foxmux: foxmux.c test.c foxmux.h config.h config.mk
	${CC} ${CFLAGS} -o $@ foxmux.c test.c ${LDFLAGS}

clean:
	rm -f libfoxmux.a test-foxmux ${OBJ}

.PHONY: all clean test
