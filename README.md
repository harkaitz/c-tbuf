# TBUF

Buffer the output of a command and save to a file only on success.

    $ tbuf --help
    Usage: tbuf [-o OUT][-a (append)][-b BLEN] -- COMMAND...

    $ tbuf -o /tmp/a -- date
    $ cat /tmp/a
    Mon Mar 23 06:18:47 PM CET 2026
    
    $ tbuf -o /tmp/a -- false
    $ cat /tmp/a
    Mon Mar 23 06:18:47 PM CET 2026
    
    $ tbuf -o /tmp/a -- true
    $ cat /tmp/a
    $

## Building

You need a C99 compiler and a POSIX make (bmake, make, ...)

    $ make
    cc -o tbuf tbuf.c -Wall -g3 -std=c99
    $ sudo make install


## Style guide

This project follows the OpenBSD kernel source file style guide (KNF).

Read the guide [here](https://man.openbsd.org/style).

## Collaborating

Feel free to open bug reports and feature/pull requests.

More software like this here:

1. [https://harkadev.com/prj/](https://harkadev.com/prj/)
2. [https://devreal.org](https://devreal.org)
