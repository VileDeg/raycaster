#include <common/logging.h>

LogLevel s_Runtime_log_level = ERROR_LEVEL_WARN;

void log_vwrite(
    LogLevel level, 
    FILE *stream, 
    const char *level_str,
    const char *func, 
    const char *fmt, 
    va_list args
) {
    if (level < s_Runtime_log_level) {
        return;
    }
    fprintf(stream, "[%s]: %s: ", func, level_str);
    vfprintf(stream, fmt, args);
    fputc('\n', stream);
}
