#ifndef EB_PROCESS_H
#define EB_PROCESS_H
enum process_state { PROCESS_EXITED, PROCESS_SIGNALED };
struct process_result { enum process_state state; int code; };

/* Start an explicitly selected executable, no shell, then reap it. argv must
 * include argv[0] and terminate with NULL. Pass arguments as separate entries.
 * Return 0 with normal status, or a positive POSIX error (out is unchanged). */
int process_run(const char *path, char *const argv[], struct process_result *out);
#endif
