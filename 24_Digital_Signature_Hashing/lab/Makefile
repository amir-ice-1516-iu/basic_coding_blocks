CC ?= cc
LDLIBS += -lcrypto
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2

.PHONY: all demo test clean
all: build/demo build/test_block
demo: build/demo
	./build/demo
test: build/test_block
	./build/test_block
	@printf '%s\n' 'All tests passed.'

build:
	mkdir -p build
build/demo: demo.c block.c block.h rfc8032_example.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) demo.c block.c $(LDLIBS) -o $@
build/test_block: test_block.c block.c block.h rfc8032_example.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -UNDEBUG $(LDFLAGS) test_block.c block.c $(LDLIBS) -o $@
clean:
	rm -f build/demo build/test_block

# Each entry has its own main and can also be built/run by name.
EXAMPLE_SRC := $(sort $(wildcard examples/*.c))
EXAMPLE_BIN := $(patsubst examples/%.c,.c-examples/%,$(EXAMPLE_SRC))

.PHONY: examples clean-examples
examples: $(EXAMPLE_BIN)
	@set -e; for bin in $(EXAMPLE_BIN); do printf '\n%s\n' "$$bin"; "./$$bin"; done

.c-examples:
	mkdir -p $@

.c-examples/%: examples/%.c block.c block.h rfc8032_example.h Makefile | .c-examples
	$(CC) $(CPPFLAGS) $(CFLAGS) -UNDEBUG $(THREAD_FLAGS) -I. $< block.c $(LDFLAGS) $(LDLIBS) -o $@

run-%: .c-examples/%
	./$<

clean: clean-examples
clean-examples:
	rm -rf -- .c-examples
