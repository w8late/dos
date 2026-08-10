#ifndef INCLUDE_DOS_LOG_H
#define INCLUDE_DOS_LOG_H

#include <stdio.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { 
    DOS_LOG_INFO = 0,
    DOS_LOG_TRACE, // log levels
    DOS_LOG_WARNING,
    DOS_LOG_ERROR,
};

extern const char *dos__lvl_to_str(int level);
extern void dos__log_msg_to_file(FILE *fp, const char *filename, int line, int level, const char *msg, ...);

#define DOS_LOG_MSG_TO_FILE(f, l, m, ...) dos__log_msg_to_file(f, __FILE__, __LINE__, l, m, __VA_ARGS__)
#define DOS_LOG_MSG(l, m, ...) DOS_LOG_MSG_TO_FILE(stdout, l, m, __VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif // INCLUDE_DOS_LOG_H

#ifdef DOS_LOG_IMPLEMENTATION

const char *dos__lvl_to_str(int level) 
{
    #define DOS__CASE(n) case DOS_LOG_ ## n : return #n; 
    switch(level) {
        DOS__CASE(INFO)
        DOS__CASE(TRACE)
        DOS__CASE(WARNING)
        DOS__CASE(ERROR)
    }
    #undef DOS__CASE
    return "UNKNOWN_LEVEL"; 
}

void dos__log_msg_to_file(FILE *fp, const char *filename, int line, int level, const char *msg, ...) 
{
    va_list list;
    va_start(list, msg);
    fprintf(fp, "(%-10s@%4d) [%s]: ", filename, line, dos__lvl_to_str(level));
    vfprintf(fp, msg, list);
    fprintf(fp,"\n");
    va_end(list);
}

#endif // DOS_LOG_IMPLEMENTATION