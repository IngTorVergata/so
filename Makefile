CC ?= cc
CFLAGS ?= -std=gnu11 -O2 -g -Wall -Wextra -Werror -Wno-unused-result
WINCC ?= x86_64-w64-mingw32-gcc
B := build

LIB := $(wildcard lib/*.c)
UNIX := $(wildcard labs/*/*.c)
MODULES := labs/c-basics/modules
LINUX := $(wildcard labs/*/linux/*.c)
WINDOWS := $(wildcard labs/*/windows/*.c)
SOURCES := $(LIB) $(wildcard lib/*.h) $(UNIX) $(LINUX) $(WINDOWS) $(wildcard $(MODULES)/*.c) $(wildcard labs/*.h tests/*.c tools/*.c)

.PHONY: check test labs windows format format-check structure demos materiale models math docs site clean

check: format-check test labs structure demos

# The calculator, the tests of the models and every UNIX lab, compiled with warnings as errors.
$(B)/so-calc: tools/so-calc.c $(LIB) $(wildcard lib/*.h)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) tools/so-calc.c $(LIB) -o $@ -lm

$(B)/test_lib: tests/test_lib.c $(LIB) $(wildcard lib/*.h)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -fsanitize=address,undefined tests/test_lib.c $(LIB) -o $@ -lm

# Each file is compiled on its own; the linker puts them together, in the order it receives them.
$(B)/$(MODULES)/%.o: $(MODULES)/%.c labs/common.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(B)/$(MODULES)/program: $(addprefix $(B)/$(MODULES)/,main.o a.o b.o)
	$(CC) $^ -o $@

$(B)/$(MODULES)/swapped: $(addprefix $(B)/$(MODULES)/,main.o b.o a.o)
	$(CC) $^ -o $@

# No library and no standard environment: _start is in the file.
$(B)/labs/c-basics/linux/nostart: labs/c-basics/linux/nostart.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -nostdlib -static $< -o $@

$(B)/labs/%: labs/%.c labs/common.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $< -o $@ -pthread

$(B)/labs/%.exe: labs/%.c labs/common-win.h
	@mkdir -p $(@D)
	$(WINCC) -std=gnu11 -O2 -D__USE_MINGW_ANSI_STDIO=1 -Wall -Wextra -Werror $< -o $@ -lws2_32 -luser32 -ladvapi32

test: $(B)/test_lib $(B)/so-calc
	$(B)/test_lib
	sh tests/so-calc.sh $(B)/so-calc

# Runs every UNIX lab: each one checks its own results and fails if they are not the expected ones.
RUN := $(UNIX:%.c=$(B)/%) $(B)/$(MODULES)/program $(B)/$(MODULES)/swapped
ifeq ($(shell uname -s),Linux)
RUN += $(LINUX:%.c=$(B)/%)
endif
labs: $(RUN)
	@bad=; for l in $(RUN); do echo "== $${l#$(B)/labs/}"; $$l || bad="$$bad $$l"; done; [ -z "$$bad" ] || { echo "failed:$$bad"; exit 1; }

# Cross-compiles the Windows labs from another system; on Windows, scripts/windows.sh also runs them (Debian and Ubuntu: apt install gcc-mingw-w64-x86-64).
windows: $(WINDOWS:%.c=$(B)/%.exe)

format:
	clang-format -i $(SOURCES)

format-check:
	clang-format --dry-run --Werror $(SOURCES)

structure:
	python3 scripts/check_structure.py

# The step-by-step demos of the pages must show what the programs really print.
demos:
	python3 scripts/check_demos.py

# The teacher's examples, for private study: downloaded from the page of the course and put in order with our
# clang-format style. The folder is ignored by git.
materiale:
	sh scripts/materiale.sh

# Needs docs/node_modules (make site once).
math:
	cd docs && node check-math.ts

# The boxes where the reader changes the values must give the same answers as the C models.
models: $(B)/so-calc
	cd docs && node check-models.ts

# The documentation website (docs/): live at http://localhost:5173, or built into docs/dist/.
docs:
	cd docs && npm install --silent && npm run dev

site:
	cd docs && npm install --silent && npm run build

clean:
	rm -rf $(B)
