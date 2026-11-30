CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror -pedantic
BUILD := .build
.PHONY: demo test clean shared
demo: $(BUILD)/demo
	./$(BUILD)/demo
test: $(BUILD)/test
	./$(BUILD)/test
$(BUILD):
	mkdir -p $@
$(BUILD)/demo: demo.c block.c block.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) demo.c block.c $(LDLIBS) -o $@
$(BUILD)/test: test_block.c block.c block.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -UNDEBUG $(LDFLAGS) test_block.c block.c $(LDLIBS) -o $@
shared: $(BUILD)/libblock.so
$(BUILD)/libblock.so: block.c block.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC -shared $(LDFLAGS) block.c $(LDLIBS) -o $@
clean:
	rm -rf $(BUILD)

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
