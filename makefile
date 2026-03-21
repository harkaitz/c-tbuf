.POSIX: # POSIX Makefile, use make,gmake,pdpmake,bmake
.SUFFIXES:
.PHONY: all clean install check

PROJECT    =c-tbuf
VERSION    =1.0.0
CC         =$(TPREFIX)cc
CFLAGS     =-Wall -g3 -std=c99
PROGS      =tbuf
PREFIX     =/usr/local
TOOLCHAINS =noarch

all: $(PROGS)
clean:
	rm -f $(PROGS)
install:
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 755 $(PROGS) $(DESTDIR)$(PREFIX)/bin
check:

tbuf: tbuf.c
	$(CC) -o $@ tbuf.c $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) $(LIBS)


