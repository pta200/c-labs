#include <stdlib.h>
#include <dlfcn.h>
#include "lablib.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#ifdef __GNUC__
__extension__
#endif

typedef int (*dynload_func) (const char *data);

char * add_multiple_msg(int count, ...) {
    va_list args;
    char *msg = malloc(1); 
    char *next_str;

    va_start(args, count);

    for(int i=0; i<count; i++) {
        next_str = va_arg (args, char*);
        size_t new_size = strlen(msg) + strlen(next_str) + 1;
        char *tmp = realloc(msg, new_size);
        msg = tmp;
        strcat(msg, next_str);

    }

    va_end (args);

    return msg;

}

int main(int argc, char *argv[]) {

    int rc = 0;
    if (argc != 4) exit_app("Usage dynload libex.so <function_name> <data>");

    char *lib_file = argv[1];
    char *run_func = argv[2];
    char *data = argv[3];
    char *msg;

    void *lib = dlopen(lib_file, RTLD_NOW);
    if (lib == NULL) {
        asprintf(&msg, "Failed to load library %s",  dlerror());
        exit_app(msg);
        free(msg);
    }
    /*
    ISO C standard does not guarantee that a data pointer (like void *) can be safely converted to a function pointer.
    If you are using GCC, you can use the __extension__ keyword to tell the compiler to allow this specific conversion without warning
    */
    dynload_func func = (__extension__ (dynload_func)dlsym(lib, run_func));
    if (func == NULL) {
        // asprintf(&msg, "Didn't find function %s %s %s", run_func, lib_file, dlerror());
        // exit_app(msg);
        // free(msg);
        exit_app(add_multiple_msg(3, run_func, lib_file, dlerror()));
    }

    rc = func(data);
    printf("%d", rc);
    rc = dlclose(lib);
    printf("%d", rc);

    return 0;
    
}