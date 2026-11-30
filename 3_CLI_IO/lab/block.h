#ifndef CB_ALARM_CLI_H
#define CB_ALARM_CLI_H

#include <stdio.h>

enum cb_cli_status { CB_CLI_OK = 0, CB_CLI_ALARM = 1, CB_CLI_USAGE = 2, CB_CLI_IO = 3 };

/* Command arguments exclude the executable name. NULL argv is allowed only
 * when argc is zero. Streams stay open. */
enum cb_cli_status cb_alarm_cli(int argc, const char *const argv[],
                                FILE *output, FILE *errors);

#endif
