CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
BUILD ?= .build

.PHONY: all demo test clean
all: demo test
demo: $(BUILD)/demo
	./$(BUILD)/demo
test: $(BUILD)/test_block
	./$(BUILD)/test_block

$(BUILD):
	mkdir -p $@
$(BUILD)/demo: demo.c block.c block.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) demo.c block.c $(LDLIBS) -o $@
$(BUILD)/test_block: test_block.c block.c block.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -UNDEBUG $(LDFLAGS) test_block.c block.c $(LDLIBS) -o $@

clean:
	rm -rf -- "$(BUILD)"

.PHONY: shared
shared: $(BUILD)/libpresenter.so
$(BUILD)/libpresenter.so: block.c block.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC -shared $(LDFLAGS) block.c $(LDLIBS) -o $@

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
