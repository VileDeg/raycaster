#ifndef STRINGT_H
#define STRINGT_H

#include <string.h>
#include <stdlib.h>

#include <common/error_handling.h>
#include <common/defines.h>
#include <common/stdlib_overrides.h>

#define STRING_GROWTH_FACTOR 2
#define STRING_MAX_CAPACITY 32,768 // 32 MiB

#define STRING_ERROR_LEVEL 1
//#define STRING_ERROR_LEVEL_PROPAGATE ERROR_LEVEL_PROPAGATE
//#define STRING_RETURN_ERROR(_Error) RETURN_ERROR(_Error, STRING_ERROR_LEVEL_PROPAGATE)

#define STRING_ENOCAP ERROR_MAKE(1, STRING_ERROR_LEVEL)

// TODO: make string hold data on stack when short
typedef struct {
    char* data;
    size_t size;
    size_t capacity;
} String;

String* string_create() {
    String* str = malloc(sizeof(String));
    memset(str, 0, sizeof(String));
    return str;
}

// TODO: move to .c
int _string_append_string(String* dest, const char* src, size_t len) {
    if(dest->size + len <= dest->capacity) {
        size_t newcap = max(
            dest->capacity + len,
            dest->capacity * STRING_GROWTH_FACTOR
        );
        if(newcap > STRING_MAX_CAPACITY) {
            STRING_RETURN_ERROR(STRING_ENOCAP);
        }
        dest->data = realloc(
            dest->data, 
            newcap
        );
    }
}

int string_append_cstring(String* dest, const char* src) {
    size_t len = strlen(src);
    return _string_append_string(dest, src, len);
}

int string_append_string(String* dest, String* src) {
    return _string_append_string(dest, src, src->size);
}

int string_append_char(String* dest, char c) {
    static char buf[2];
    buf[0] = c;
    buf[1] = 0;
    return _string_append_string(dest, buf, 1);
}


void string_destroy(String* str) {
    free(str->data);
    free(str);
}

#endif // !STRINGT_H
