#ifndef LOGGING_H
#define LOGGING_H

#include <stdarg.h>
#include <stdio.h>

// Two-step indirection forces arguments to expand before token pasting
#define CONCAT_IMPL(a, b) a##b
#define CONCAT(a, b)      CONCAT_IMPL(a, b)

#define ERROR_LEVEL_LIST(X) \
    X(1, INFO,  stdout) \
    X(2, WARN,  stdout) \
    X(3, ERROR, stderr) \
    X(4, FATAL, stderr)

#define ERROR_LEVEL_ENUM_PREF ERROR_LEVEL_

#define ERROR_LEVEL_ENUM_VAL(_Name) CONCAT(ERROR_LEVEL_ENUM_PREF, _Name)

typedef enum {
#define X(val, name, stream) ERROR_LEVEL_ENUM_VAL(name) = val,
    ERROR_LEVEL_LIST(X)
#undef X
    ERROR_LEVEL_NONE = 99
} LogLevel;

// Compile-time floor: override via compiler flag, e.g. -DLOG_MIN_LEVEL=ERROR_LEVEL_ERROR
#ifndef LOG_MIN_LEVEL
#define LOG_MIN_LEVEL ERROR_LEVEL_INFO
#endif

// Runtime floor: adjustable dynamically while the program runs
extern LogLevel s_Runtime_log_level;

extern void log_vwrite(
    LogLevel level, 
    FILE *stream, 
    const char *level_str,
    const char *func, 
    const char *fmt, 
    va_list args
);

// Generate LOG_INFO_IMPL, LOG_WARN_IMPL, LOG_ERROR_IMPL, LOG_FATAL_IMPL
#define X(val, name, stream)                                                       \
    static inline void LOG_##name##_IMPL(const char *func, const char *fmt, ...) { \
        va_list args;                                                              \
        va_start(args, fmt);                                                       \
        log_vwrite(ERROR_LEVEL_##name, stream, #name, func, fmt, args);            \
        va_end(args);                                                              \
    }
ERROR_LEVEL_LIST(X)
#undef X

// Compile-time gate via constant ternary expression
#define LOG_AT(level, impl, ...) \
    ((level) >= (LOG_MIN_LEVEL) ? (impl)(__func__, __VA_ARGS__) : (void)0)

#define LOG_INFO(...)  LOG_AT(ERROR_LEVEL_INFO,  LOG_INFO_IMPL,  __VA_ARGS__)
#define LOG_WARN(...)  LOG_AT(ERROR_LEVEL_WARN,  LOG_WARN_IMPL,  __VA_ARGS__)
#define LOG_ERROR(...) LOG_AT(ERROR_LEVEL_ERROR, LOG_ERROR_IMPL, __VA_ARGS__)
#define LOG_FATAL(...) LOG_AT(ERROR_LEVEL_FATAL, LOG_FATAL_IMPL, __VA_ARGS__)

#endif // !LOGGING_H
