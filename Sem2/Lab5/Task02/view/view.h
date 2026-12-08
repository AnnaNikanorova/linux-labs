#ifndef VIEW_H
#define VIEW_H
#include "model.h"
void view_menu(void);
void view_pdata(const PdataResult* r);
void view_wait(const WaitResult* r);
void view_waitpid(const WaitpidResult* r);
void view_nice(const NiceResult* r);
void view_zombie_created(pid_t pid);
void view_zombie_reaped(const WaitResult* r);
void view_msg(const char* s);
void view_ask(const char* s);
void view_bye(void);
#endif
