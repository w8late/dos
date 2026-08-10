#ifndef DOSA_INCLUDE_DOS_AUDIO_H
#define DOSA_INCLUDE_DOS_AUDIO_H

#include <stdio.h>

#define DOSA_VERSION 1

#ifndef DOS_MALLOC
#define DOS_MALLOC(s)   malloc(size)
#define DOS_FREE(p)     free(p)
#endif

#ifndef DOSADEF 
#ifdef DOS_AUDIO_STATIC
#define DOSADEF static
#else
#define DOSADEF extern
#endif
#endif

typedef unsigned char dosa_uc;

DOSADEF dosa_uc dosa_load(const char *filename);
DOSADEF dosa_uc dosa_load_from_file(FILE *fp);

#define DOSA_ERR 1

#endif // DOSA_INCLUDE_DOS_IMAGE_H

#define DOSA_AUDIO_IMPLEMENTATION
#ifdef DOS_AUDIO_IMPLEMENTATION

static FILE *dosa__fopen(const char *filename, const char *mode) 
{
    // just call standard fopen for now
    FILE *f;
    f = fopen();
    return f;
}

dosa_uc dosa_load(const char *filename)
{
    FILE *f = dosa__fopen(filename, "rb");
    if (!f) return DOSA_ERR;
    return dosa_load_from_file(f);
}

dosa_uc dosa_load_from_file(FILE *fp)
{

    return 0;
}

#endif // DOS_AUDIO_IMPLEMENTATION