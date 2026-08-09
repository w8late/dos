#ifndef INCLUDE_DOS_SHARED_PTR_H
#define INCLUDE_DOS_SHARED_PTR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdlib.h>

#ifndef DOS_MALLOC
#define DOS_MALLOC(s)   malloc(size)
#define DOS_FREE(p)     free(p)
#endif

typedef struct {
    int rcount;
} dos__sp_header;

extern void *dos_malloc_shared(size_t size);
extern void *dos_share(void *ptr);
extern void dos_free_shared(void *ptr);

#ifdef __cplusplus
}
#endif

#endif // INCLUDE_DOS_LOG_H

#ifdef DOS_SHARED_PTR_IMPLEMENTATION

#define dos__gethd(p) ((p)-sizeof(dos__sp_header))

void *dos_malloc_shared(size_t size) {
    void *ptr = DOS_MALLOC(size+sizeof(dos__sp_header));
    dos__sp_header *hdr = dos__gethd(ptr);
    hdr->rcount = 1;
    return ptr+sizeof(dos__sp_header);
}

void *dos_share(void *ptr) {
    dos__sp_header *hdr = dos__gethd(ptr);
    __atomic_fetch_add(&hdr->rcount, 1, __ATOMIC_RELAXED);
    return ptr;
}

#define dos__vcast(p) (*(void**)p)

void dos_free_shared(void *ptr) {
    dos__sp_header *hdr = dos__gethd(dos__vcast(ptr));
    __atomic_fetch_sub(&hdr->rcount, 1, __ATOMIC_RELAXED);
    if (hdr->rcount == 0) 
        DOS_FREE(hdr);
    dos__vcast(ptr) = NULL;
}

#endif // DOS_SHARED_PTR_IMPLEMENTATION