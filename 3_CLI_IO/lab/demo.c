#include "block.h"

int main(int argc, char **argv)
{
    const char *args[5];
    if (argc == 1) {
        const char *sample[] = {"20"};
        return cb_alarm_cli(1, sample, stdout, stderr);
    }
    if (argc - 1 > 5) {
        return cb_alarm_cli(0, NULL, stdout, stderr);
    }
    for (int i = 1; i < argc; ++i) args[i - 1] = argv[i];
    return cb_alarm_cli(argc - 1, args, stdout, stderr);
}
