#ifndef INCLUDE_DOS_LOG_H
#define INCLUDE_DOS_LOG_H

#include <stdio.h>

#ifdef _cplusplus
extern "C" {
#endif

enum { 
    DOS_LOG_INFO = 0,
    DOS_LOG_TRACE, // log levels
    DOS_LOG_WARNING,
    DOS_LOG_ERROR,
};

extern const char *dos__lvl_to_str(int level);
extern void dos__log_msg_to_file(FILE *fp, const char *filename, int line, const char *msg, int lvl);

#define DOS_LOG_MSG_TO_FILE(f, m, l, ...) dos__log_msg_to_file(f, __FILE__, __LINE__, m, l)
#define DOS_LOG_MSG(m, l) DOS_LOG_MSG_TO_FILE(stdout, m, l)

#ifdef _cplusplus
}
#endif

#endif // INCLUDE_DOS_LOG_H

#define DOS_LOG_IMPLEMENTATION
#ifdef DOS_LOG_IMPLEMENTATION

const char *dos__lvl_to_str(int level) {

    #define DOS__CASE(n) case DOS_LOG_ ## n : return #n; 
    switch(level) {
        DOS__CASE(INFO)
        DOS__CASE(TRACE)
        DOS__CASE(WARNING)
        DOS__CASE(ERROR)
    }
    return "UNKNOWN_LEVEL";
    #undef DOS__CASE
}

void dos__log_msg_to_file(FILE *fp, const char *filename, int line, const char *msg, int level) {
    fprintf(fp, "(%-10s@%4d) [%s]: %s\n", filename, line, dos__lvl_to_str(level), msg);
}

#endif // DOS_LOG_IMPLEMENTATION