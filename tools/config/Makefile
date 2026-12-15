PROG=   nbconfig

SRCS=   files.c gram.c hash.c lint.c main.c mkdevsw.c mkheaders.c mkioconf.c mkmakefile.c mkswap.c pack.c scan.c sem.c util.c

OBJS=   ${SRCS:.c=.o}

YACC?=  bison -y
LEX?=   flex

LIBBSD_CFLAGS!= pkg-config --cflags libbsd-overlay
LIBBSD_LIBS!=   pkg-config --libs libbsd-overlay

CFLAGS+= -O2 -Wall -I. ${LIBBSD_CFLAGS} -include compat.h
LDFLAGS+= ${LIBBSD_LIBS}

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${CFLAGS} -o ${.TARGET} ${OBJS} ${LDFLAGS}

gram.c gram.h: gram.y
	${YACC} -d -o gram.c ${.ALLSRC}

scan.c: scan.l gram.h
	${LEX} -o ${.TARGET} ${.ALLSRC:[1]}

# Ensure gram.h is generated before compiling objects that include it
${OBJS}: gram.h

clean:
	rm -f ${PROG} ${OBJS} gram.c gram.h scan.c

.PHONY: all clean