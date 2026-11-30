CC ?= cc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra -Werror -pedantic
CPPFLAGS ?=
LDFLAGS ?=
LDLIBS ?=
THREAD_FLAGS ?= -pthread
.PHONY: demo test clean
demo: demo.bin
	./demo.bin
test: test.bin
	./test.bin
demo.bin: block.c block.h demo.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(THREAD_FLAGS) block.c demo.c $(LDFLAGS) $(LDLIBS) -o $@
test.bin: block.c block.h test_block.c
	$(CC) $(CPPFLAGS) $(filter-out -DNDEBUG,$(CFLAGS)) -UNDEBUG $(THREAD_FLAGS) block.c test_block.c $(LDFLAGS) $(LDLIBS) -o $@
clean:
	rm -f demo.bin test.bin

# Each entry has its own main and can also be built/run by name.
EXAMPLE_SRC := $(sort $(wildcard examples/*.c))
EXAMPLE_BIN := $(patsubst examples/%.c,.c-examples/%,$(EXAMPLE_SRC))

.PHONY: examples clean-examples
examples: $(EXAMPLE_BIN)
	@set -e; for bin in $(EXAMPLE_BIN); do printf '\n%s\n' "$$bin"; "./$$bin"; done

.c-examples:
	mkdir -p $@

.c-examples/%: examples/%.c block.c block.h Makefile | .c-examples
	$(CC) $(CPPFLAGS) $(CFLAGS) -UNDEBUG $(THREAD_FLAGS) -I. $< block.c $(LDFLAGS) $(LDLIBS) -o $@

run-%: .c-examples/%
	./$<

clean: clean-examples
clean-examples:
	rm -rf -- .c-examples
