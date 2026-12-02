#define __STDC_LIB_EXT1__
#define __STDC_WANT_LIB_EXT1__ 1
#include <stdio.h>

#include <ctype.h>

#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include <types/stringt.h>
#include <common/logging.h>
#include <common/error_handling.h>

/*
* Errors:
*/
#define TEMPL_EFILE ERROR_MAKE(1)

#ifdef _WIN32
#define LE \r\n
#else
#define LE \n
#endif

const char* help_message = 
"NAME\n\
templater \n\
    [-f | --files <INPUT_FILES ...>] \n\
    [-t | --type <TYPE_NAME>] \n\
    [-d | --data <DATA_TYPE_NAME>] \n\
    [-o | --output_dir <DIR>] \n\
    [-m | --mark <PLACEHOLDER_MARK>] \n\
DESCRIPTION \n\
    Generates type header and source file based on a provided template. \n\
PARAMS \n\
    [-f | --files <INPUT_FILES ...>] \n\
        List of template files to be used for type generation along with their substitions. \n\
        Of the form (FILE_NAME{(NAME=VALUE,)*};)*. Spaces in-between not supported.\
    \n\
    TODO\
";


typedef struct {
    const char* shortt;
    const char* longg;
    char* dest; // where to store the arg value
} ArgSpec;


typedef struct {
    const char* key;
    const char* value;
} KeyValue;




void kv_destroy(void* kv) {
    free(((KeyValue*)kv)->key);
    free(((KeyValue*)kv)->value);
}


void parse_args(int argc, char** argv, ArgSpec* arg_spec_list, int num_args) {
    int args_found = 0;
    char* current_dest = NULL;
    for(int i = 0; i < argc && args_found < num_args; ++i) {
        char* arg = argv[i];
        if(arg[0] != '-') {
            if(!current_dest) {
                continue;
            }
            current_dest = arg;
            continue;
        }
        // Next flag found, reset current destination
        current_dest = NULL;

        if(arg[1] == '-') {
            for(int s = 0; s < num_args; ++s) {
                if(!strcmp(arg_spec_list[s].longg, arg + 2)) {
                    current_dest = arg_spec_list[s].dest;
                    ++args_found;
                }
            }
        } else {
            for(int s = 0; s < num_args; ++s) {
                if(!strcmp(arg_spec_list[s].shortt, arg + 1)) {
                    arg_spec_list[s].dest = arg + 1;
                    ++args_found;
                }
            }
        }
    }
}


typedef KeyValue DataType;

typedef struct Flist {
    DataType data;
    struct Flist* next;
} Flist;

Flist* flist_create() {
    return malloc(sizeof(Flist));
}

typedef void (*DestroyFn)(void*);

void flist_destroy(Flist* head, DestroyFn destroy) {
    destroy((void*)&head->data);
    while(head->next) {
        head = head->next;
    }
}

Flist* flist_push_back(Flist* head, DataType data) {
    while(head->next) {
        head = head->next;
    }
    head->next = malloc(sizeof(Flist));
    head->next->data = data;
    return head->next;
}

typedef struct {
    Flist* kv_pairs;
    char* filename;
} FileInfo;


char* clone_string_region(char* start, char* end) {
    size_t keylen = end - start + 1;
    char* result = malloc(keylen);
    if(!result || strncpy_s(result, keylen, start, keylen)) {
        return NULL;
    }
    return result;
}

/*
KeyValue parse_name_value_pairs(
    char* str,
    char kv_delim,
) {
    KeyValue pair = { NULL, NULL };
    for(char* it = str; it; ++it) {
        if(*it == kv_delim) {
            if(pair.key) {
                continue;
            }
            if(!(pair.key = clone_string_region(str, it))) {
                exit(1);
            }
        } else if(*it == pairs_delim) {
            if(!pair.key) {
                continue;
            }
            if(!(pair.value = clone_string_region(str, it))) {
                exit(1);
            }
            flist_push_front(pairs, pair);
            pair = (KeyValue){ NULL, NULL };
        }
    }
    if(*it != kv_delim) {

    }
}
*/

// str must be null-terminated
int parse_name_value_pairs(
    char* str, 
    Flist* pairs, 
    char kv_delim, 
    char pairs_delim
) {
    KeyValue pair = { NULL, NULL };
    for(char* it = str; it; ++it) {
        if(*it == kv_delim) {
            if(pair.key) {
                continue;
            }
            if(!(pair.key = clone_string_region(str, it))) {
                exit(1);
            }
        } else if(*it == pairs_delim) {
            if(!pair.key) {
                continue;
            }
            if(!(pair.value = clone_string_region(str, it))) {
                exit(1);
            }
            flist_push_front(pairs, pair);
            pair = (KeyValue){ NULL, NULL };
        }
    }
}

#define NUM_ARGS 4



// TODO: use logging


int main(int argc, char** argv) {
    if(argc < 2) {
        printf("%s", help_message);
        return 1;
    }

    ArgSpec arg_spec[NUM_ARGS] = {
        {
            .shortt = "f",
            .longg = "file"
        },
        /*{
            .shortt = "t",
            .longg  = "type"
        },*/
        {
            .shortt = "d",
            .longg = "data"
        },
        {
            .shortt = "o",
            .longg = "output_dir"
        },
        {
            .shortt = "m",
            .longg = "mark"
        },
    };

    parse_args(argc - 1, argv + 1, arg_spec, NUM_ARGS);

    char* filename = arg_spec[0].dest;
    char* data_type = arg_spec[1].dest;
    char* output_dir = arg_spec[2].dest;
    char* mark = arg_spec[3].dest;

    // Required arguments
    if(!filename) {

        /*printf("%s", help_message);
        return 1;*/
    }

    if(!data_type) {
        data_type = "int";
    }
    if(!mark) {
        mark = "%";
    }

    FILE* file = NULL;
    if(!filename) {
        file = stdin;
    } else if(fopen_s(file, filename, "r") || file == NULL) {
        perror("fopen_s");
    }

    // Make pre/post -fix
    
    
    for(int c = fgetc(file); c != EOF; c = fgetc(file)) {
        // TODO
    }

    if(ferror(file)) {
        RETURN_ERROR(TEMPL_EFILE, "File error on input");
    }
    
    if(file != stdin) {
        fclose(file);
    }
}