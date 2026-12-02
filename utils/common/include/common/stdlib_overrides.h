#ifndef STDLIB_OVERRIDES
#define STDLIB_OVERRIDES

// #include <stdatomic.h>

#include "error_handling.h"
#include "logging.h"

// TODO: move to overrides.h
#define perror(_Msg) do{ if(errno != 0) perror(_Msg); } while(0)

void* malloc_safe(size_t size) {
    void* ptr = malloc(size);
    if(!ptr) {
        /*static _Thread_local char buf[16] = { '\0' };
        strerror_s(buf, 16, errno);*/
        LOG_FATAL("malloc failed: %s"); // , buf
        perror("malloc failed");
        exit(1);
    }
    return ptr;
}

#define malloc(_Size) malloc_safe(_Size) 

#endif // !STDLIB_OVERRIDES
