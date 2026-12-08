#ifndef MODEL_H
#define MODEL_H
#include <sys/types.h>

typedef struct { pid_t parent_pid, parent_ppid, child_pid; int parent_a, child_a; } PdataResult;
typedef struct { pid_t child_pid; int exited_ok, exit_code, signaled, term_signal; } WaitResult;
typedef struct { pid_t child_pid; int polls, exited_ok, exit_code, signaled; } WaitpidResult;
typedef struct { int old_nice, new_nice, ok; } NiceResult;

int model_pdata_demo(PdataResult* out);
int model_wait_demo(const char* path, WaitResult* out);
int model_waitpid_demo(WaitpidResult* out);
int model_nice_demo(int inc, NiceResult* out);
pid_t model_zombie_create(void);
int model_zombie_reap(WaitResult* out);
void model_cleanup(void);
#endif
