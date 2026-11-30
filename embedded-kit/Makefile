CC ?= cc
CPPFLAGS += -Ifirmware -Ilinux
CFLAGS ?= -O2
strict = -std=c11 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wshadow
linux_src = linux/io_deadline.c linux/serial_port.c linux/file_replace.c
headers = $(wildcard firmware/*.h linux/*.h)
build ?= build

.PHONY: demo test test-firmware test-linux clean
demo: $(build)/first_steps
	$(abspath $(build)/first_steps)
test: test-firmware test-linux
test-firmware: $(build)/test_firmware
	$(abspath $(build)/test_firmware)
test-linux: $(build)/test_linux
	$(abspath $(build)/test_linux)

$(build):
	mkdir -p $@
$(build)/first_steps: examples/first_steps.c $(headers) | $(build)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(strict) $< $(LDFLAGS) -o $@
$(build)/test_firmware: tests/test_firmware.c $(headers) | $(build)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(strict) $< $(LDFLAGS) -o $@
$(build)/test_linux: tests/test_linux.c $(linux_src) $(headers) | $(build)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(strict) $< $(linux_src) $(LDFLAGS) -o $@
clean:
	rm -f $(build)/first_steps $(build)/test_firmware $(build)/test_linux
