#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <errno.h>
#include <stdlib.h>
#include "model.h"

static pid_t zombie_pid = 0;

int model_pdata_demo(PdataResult* out){
    int a = 10;
    pid_t pid = fork();
    if(pid == -1) return -1;
    if(pid == 0) { a++; _exit(a); }
    int status = 0;
    waitpid(pid, &status, 0);
    out->parent_pid = getpid(); out->parent_ppid = getppid(); out->child_pid = pid;
    out->parent_a = a; out->child_a = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    return 0;
}

int model_wait_demo(const char* path, WaitResult* out){
    pid_t pid = fork();
    if(pid == -1) return -1;
    if(pid == 0) { execlp("ls", "ls", path, (char*)NULL); _exit(127); }
    int status = 0;
    pid_t got = wait(&status);
    if(got == -1) return -1;
    out->child_pid = got; out->exited_ok = WIFEXITED(status) ? 1 : 0;
    out->exit_code = out->exited_ok ? WEXITSTATUS(status) : -1;
    out->signaled = WIFSIGNALED(status) ? 1 : 0;
    out->term_signal = out->signaled ? WTERMSIG(status) : 0;
    return 0;
}

int model_waitpid_demo(WaitpidResult* out){
    pid_t pid = fork();
    if(pid == -1) return -1;
    if(pid == 0) { for(int i = 0; i < 5; i++) sleep(1); _exit(5); }
    int status = 0, polls = 0;
    while(waitpid(pid, &status, WNOHANG) == 0) { polls++; usleep(500000); }
    out->child_pid = pid; out->polls = polls;
    out->exited_ok = WIFEXITED(status) ? 1 : 0;
    out->exit_code = out->exited_ok ? WEXITSTATUS(status) : -1;
    out->signaled = WIFSIGNALED(status) ? 1 : 0;
    return 0;
}

int model_nice_demo(int inc, NiceResult* out){
    errno = 0;
    int old = getpriority(PRIO_PROCESS, 0);
    if(old == -1 && errno) { out->ok = 0; return -1; }
    errno = 0;
    int nw = nice(inc);
    if(nw == -1 && errno) { out->ok = 0; return -1; }
    out->old_nice = old; out->new_nice = nw; out->ok = 1;
    return 0;
}

pid_t model_zombie_create(void){
    if(zombie_pid > 0) return zombie_pid;
    pid_t pid = fork();
    if(pid == -1) return -1;
    if(pid == 0) _exit(0);
    zombie_pid = pid;
    return pid;
}

int model_zombie_reap(WaitResult* out){
    if(zombie_pid <= 0) return 0;
    int status = 0;
    pid_t got = waitpid(zombie_pid, &status, 0);
    if(got == -1) { zombie_pid = 0; return -1; }
    out->child_pid = got; out->exited_ok = WIFEXITED(status) ? 1 : 0;
    out->exit_code = out->exited_ok ? WEXITSTATUS(status) : -1;
    out->signaled = WIFSIGNALED(status) ? 1 : 0;
    out->term_signal = out->signaled ? WTERMSIG(status) : 0;
    zombie_pid = 0;
    return 1;
}

void model_cleanup(void){
    if(zombie_pid > 0) { int st; waitpid(zombie_pid, &st, 0); zombie_pid = 0; }
}
