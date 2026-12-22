CC ?= cc
CFLAGS ?= -O2 -std=c99 -Wall -Wextra -Werror
PYTHON ?= python3
.PHONY: all test clean
all: libhpcore.so
libhpcore.so: math/addsub_backend.h math/rounding_backend.h math/decimal_digits.h math/decimal_backend.h nut/nut.c nut/alu.c nut/nut.h math/sqrt.c math/sqrt.h math/real.c math/real.h math/muldiv.c math/muldiv.h math/addsub.c math/addsub.h math/finalize.h math/range.c math/range.h math/trans.c math/trans.h math/trig.c math/trig.h
	$(CC) $(CFLAGS) -fPIC -shared nut/nut.c nut/alu.c math/sqrt.c math/real.c math/muldiv.c math/addsub.c math/range.c math/trans.c math/trig.c -o $@
test: libhpcore.so
	$(PYTHON) tests/test_core.py
	$(PYTHON) tests/test_alu.py
	$(PYTHON) tests/test_real.py
	$(PYTHON) tests/test_muldiv.py
	$(PYTHON) tests/test_addsub.py
	$(PYTHON) tests/test_range.py
	$(PYTHON) tests/test_trans.py
	$(PYTHON) tests/test_power.py
	$(PYTHON) tests/test_trig.py
	$(PYTHON) tests/test_inverse_trig.py
	$(PYTHON) tests/test_hyperbolic.py
clean:
	rm -f libhpcore.so
