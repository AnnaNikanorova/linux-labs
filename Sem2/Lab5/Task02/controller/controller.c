#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "controller.h"
#include "model.h"
#include "view.h"

static int read_choice(void){
    char buf[64];
    if(!fgets(buf, sizeof buf, stdin)) return 0;
    return (int)strtol(buf, NULL, 10);
}

void controller_run(int argc, char **argv){
    // ИЗМЕНЕНО: Поддержка инициализации из аргументов командной строки
    if (argc >= 3 && strcmp(argv[1], "nice") == 0) {
        int inc = atoi(argv[2]);
        NiceResult r;
        view_msg("Режим командной строки: изменение nice");
        if(model_nice_demo(inc, &r) == 0) view_nice(&r);
        else view_msg("Ошибка изменения nice");
        model_cleanup();
        return;
    }

    for(;;){
        view_menu();
        switch(read_choice()){
        case 1: { PdataResult r; if(model_pdata_demo(&r) == 0) view_pdata(&r); else view_msg("Ошибка fork()"); break; }
        case 2: { WaitResult r; view_msg("Запускаем ls . ..."); if(model_wait_demo(".", &r) == 0) view_wait(&r); else view_msg("Ошибка fork()"); break; }
        case 3: { WaitpidResult r; if(model_waitpid_demo(&r) == 0) view_waitpid(&r); else view_msg("Ошибка fork()"); break; }
        case 4: { NiceResult r; model_nice_demo(5, &r); view_nice(&r); break; }
        case 5: { pid_t p = model_zombie_create(); if(p > 0) view_zombie_created(p); else view_msg("Ошибка создания зомби"); break; }
        case 6: { WaitResult r; int rc = model_zombie_reap(&r); if(rc == 1) view_zombie_reaped(&r); else if(rc == 0) view_msg("Зомби нет"); else view_msg("Ошибка waitpid()"); break; }
        case 0: model_cleanup(); view_bye(); return;
        default: view_msg("Неизвестный пункт меню"); break;
        }
    }
}
