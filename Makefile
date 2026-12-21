CC ?= cc
CFLAGS ?= -O2 -std=c99 -Wall -Wextra -Werror
PYTHON ?= python3
.PHONY: all test clean
all: libhpcore.so
libhpcore.so: nut/nut.c nut/nut.h math/sqrt.c math/sqrt.h
	$(CC) $(CFLAGS) -fPIC -shared nut/nut.c math/sqrt.c -o $@
test: libhpcore.so
	$(PYTHON) tests/test_core.py
clean:
	rm -f libhpcore.so
