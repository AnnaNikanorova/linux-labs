#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>       // для dlopen/dlsym
#include "controller.h"
#include "model.h"
#include "view.h"

// Указатели на функции библиотеки
static int (*p_model_pdata_demo)(PdataResult*) = NULL;
static int (*p_model_wait_demo)(const char*, WaitResult*) = NULL;
static int (*p_model_waitpid_demo)(WaitpidResult*) = NULL;
static int (*p_model_nice_demo)(int, NiceResult*) = NULL;
static pid_t (*p_model_zombie_create)(void) = NULL;
static int (*p_model_zombie_reap)(WaitResult*) = NULL;
static void (*p_model_cleanup)(void) = NULL;

static void* lib_handle = NULL;

static int load_model_lib(void) {
    // динамическая загрузка библиотеки во время выполнения
    const char* lib_path = "./libmodel.so"; 
    lib_handle = dlopen(lib_path, RTLD_LAZY);
    if (!lib_handle) {
        fprintf(stderr, "Ошибка dlopen: %s\n", dlerror());
        return -1;
    }

    p_model_pdata_demo = dlsym(lib_handle, "model_pdata_demo");
    p_model_wait_demo = dlsym(lib_handle, "model_wait_demo");
    p_model_waitpid_demo = dlsym(lib_handle, "model_waitpid_demo");
    p_model_nice_demo = dlsym(lib_handle, "model_nice_demo");
    p_model_zombie_create = dlsym(lib_handle, "model_zombie_create");
    p_model_zombie_reap = dlsym(lib_handle, "model_zombie_reap");
    p_model_cleanup = dlsym(lib_handle, "model_cleanup");

    if (!p_model_pdata_demo || !p_model_cleanup) {
        fprintf(stderr, "Ошибка dlsym: %s\n", dlerror());
        dlclose(lib_handle);
        return -1;
    }
    return 0;
}

static int read_choice(void){
    char buf[64];
    if(!fgets(buf, sizeof buf, stdin)) return 0;
    return (int)strtol(buf, NULL, 10);
}

void controller_run(int argc, char **argv){
    if (load_model_lib() != 0) {
        view_msg("Не удалось загрузить библиотеку libmodel.so");
        return;
    }

    if (argc >= 3 && strcmp(argv[1], "nice") == 0) {
        int inc = atoi(argv[2]);
        NiceResult r;
        view_msg("Режим командной строки: изменение nice");
        if(p_model_nice_demo(inc, &r) == 0) view_nice(&r);
        else view_msg("Ошибка изменения nice");
        p_model_cleanup();
        dlclose(lib_handle);
        return;
    }

    for(;;){
        view_menu();
        switch(read_choice()){
        case 1: { PdataResult r; if(p_model_pdata_demo(&r) == 0) view_pdata(&r); else view_msg("Ошибка fork()"); break; }
        case 2: { WaitResult r; view_msg("Запускаем ls . ..."); if(p_model_wait_demo(".", &r) == 0) view_wait(&r); else view_msg("Ошибка fork()"); break; }
        case 3: { WaitpidResult r; if(p_model_waitpid_demo(&r) == 0) view_waitpid(&r); else view_msg("Ошибка fork()"); break; }
        case 4: { NiceResult r; p_model_nice_demo(5, &r); view_nice(&r); break; }
        case 5: { pid_t p = p_model_zombie_create(); if(p > 0) view_zombie_created(p); else view_msg("Ошибка создания зомби"); break; }
        case 6: { WaitResult r; int rc = p_model_zombie_reap(&r); if(rc == 1) view_zombie_reaped(&r); else if(rc == 0) view_msg("Зомби нет"); else view_msg("Ошибка waitpid()"); break; }
        case 0: p_model_cleanup(); view_bye(); dlclose(lib_handle); return;
        default: view_msg("Неизвестный пункт меню"); break;
        }
    }
}
