/* Interface segregation: readers need a read operation, not a bus driver. */
#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>

struct device_ops { int (*read)(void *context, int *out); };
struct device { const struct device_ops *ops; void *context; };

int device_read(const struct device *device, int *out)
{
    if (!device || !device->ops || !device->ops->read || !out) return EINVAL;
    return device->ops->read(device->context, out);
}

static int fake_read(void *context, int *out)
{
    if (!context) return ENODEV;
    *out = *(const int *)context;
    return 0;
}

int main(void)
{
    static const struct device_ops operations = {fake_read};
    int fake = 37, value = 0;
    struct device d = {&operations, &fake};
    assert(device_read(&d, &value) == 0 && value == 37);
    d.context = NULL;
    assert(device_read(&d, &value) == ENODEV && value == 37);
    puts("device vtable: same interface, injectable driver");
}
