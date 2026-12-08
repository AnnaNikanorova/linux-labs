#include <stdio.h>
#include "view.h"

void view_menu(void){
    printf("\n Статическая библиотека (MVC) \n");
    printf("1 — fork(): независимые копии данных\n2 — wait(): запуск ls\n");
    printf("3 — waitpid()+WNOHANG: неблокирующее ожидание\n4 — nice(): повысить уступчивость на 5\n");
    printf("5 — создать зомби\n6 — похоронить зомби\n0 — выход\nВыбор: ");
    fflush(stdout);
}
void view_pdata(const PdataResult* r){ printf("Родитель PID=%d, потомок PID=%d. a родителя=%d, a потомка=%d\n", (int)r->parent_pid, (int)r->child_pid, r->parent_a, r->child_a); }
void view_wait(const WaitResult* r){ printf("Потомок PID=%d: %s, код=%d\n", (int)r->child_pid, r->exited_ok ? "завершился" : "убит сигналом", r->exit_code); }
void view_waitpid(const WaitpidResult* r){ printf("Потомок PID=%d: холостых опросов=%d, код=%d\n", (int)r->child_pid, r->polls, r->exit_code); }
void view_nice(const NiceResult* r){ printf("Уступчивость: была %d, стала %d\n", r->old_nice, r->new_nice); }
void view_zombie_created(pid_t pid){ printf("Создан зомби PID=%d. Проверьте: ps -l | grep defunct\n", (int)pid); }
void view_zombie_reaped(const WaitResult* r){ printf("Зомби PID=%d похоронен, код=%d\n", (int)r->child_pid, r->exit_code); }
void view_msg(const char* s){ printf("%s\n", s); }
void view_ask(const char* s){ printf("%s", s); fflush(stdout); }
void view_bye(void){ printf("Выход: ресурсы освобождены.\n"); }
