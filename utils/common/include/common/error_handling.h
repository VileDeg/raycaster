#ifndef ERROR_HANDLING_H
#define ERROR_HANDLING_H

#include <stdarg.h>
#include <stdlib.h>
#include <stdint.h>

#include <common/defines.h>
#include <common/logging.h>

/*
____________________________
| 3 bytes    | 1 byte      |
____________________________
| ERROR_CODE | ERROR_LEVEL |
----------------------------
*/

// TODO: define number of bytes for masks and generate masks at compile time?
// Allow 8 error levels
// To be used to define errors of a module
#define ERROR_LEVEL_MASK 0xFF
#define ERROR_CODE_MASK 0xFFFFFF

/* 
* All errors get propagated by default.
* To be used by the modules.
* Highest level is the most important.
*/


/*
* Defines the lowest level to be propagated
*/
#ifndef ERROR_LEVEL_PROPAGATE
#define ERROR_LEVEL_PROPAGATE 0
#endif // !ERROR_LEVEL_PROPAGATE


/*
* Take default level (lowest that will be propagated).
*/
#define ERROR_MAKE_1(_Code) \
    (((_Code & ERROR_CODE_MASK) << 2) | ERROR_LEVEL_PROPAGATE & ERROR_LEVEL_MASK)

/*
* Allow user to specify the level.
*/
#define ERROR_MAKE_2(_Code, _Level) (((_Code & ERROR_CODE_MASK) << 2) | _Level & ERROR_LEVEL_MASK)

/*
* TODO
*/
#define GET_ERROR_MAKE_MACRO(_1, _2, _NAME, ...) _NAME
#define ERROR_MAKE(...) GET_ERROR_MAKE_MACRO(__VA_ARGS__, ERROR_MAKE_2, ERROR_MAKE_1)(__VA_ARGS__)

/*
* Accepts an optional message.
*/
static inline void handle_error(i32 error, const char* message) {
    // Select the right log level based on error level
    i32 error_level = error & ERROR_LEVEL_MASK;
    if(message) {
        switch(error_level) {
    #define X(val, name, stream) case ERROR_LEVEL_ENUM_VAL(name): LOG_##name(message); break;
            ERROR_LEVEL_LIST(X)
    #undef X
        }
    }

    if(error_level >= ERROR_LEVEL_PROPAGATE) {
        return error;
    } else {
        exit(error & (ERROR_CODE_MASK << 2) >> 2);
    }
}

#define RETURN_ERROR_1(_Error) handle_error(_Error, NULL)
#define RETURN_ERROR_2(_Error, _Msg) handle_error(_Error, _Msg)

#define GET_RETURN_ERROR_MACRO(_1, _2, _NAME, ...) _NAME
#define RETURN_ERROR(...) GET_RETURN_ERROR_MACRO(__VA_ARGS__, RETURN_ERROR_2, RETURN_ERROR_1)(__VA_ARGS__)

#endif // !ERROR_HANDLING_H
