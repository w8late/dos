#ifndef INCLUDE_DOS_SHARED_PTR_H
#define INCLUDE_DOS_SHARED_PTR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdlib.h>

#ifndef DOS_MALLOC
    #define DOS_MALLOC(s)   malloc(s)
    #define DOS_FREE(p)     free(p)
#endif

typedef void (*dos_dtor_callback)(void *user_ptr);

extern void *dos_shared_malloc(size_t size);
extern void dos_set_shared_dtor(void *ptr, dos_dtor_callback cb);
extern void *dos_share(void *shared_ptr);
extern void *dos_weak_share(void *weak_ptr);
extern void *dos_lock(void *weak_ptr);
extern void dos_shared_free(void *ptr);
extern int dos_use_count(void *wptr);

#ifdef __cplusplus
}
#endif

#endif // INCLUDE_DOS_LOG_H

#ifdef DOS_SHARED_PTR_IMPLEMENTATION

typedef struct {
    int strong_use_count;
    void *sp_hdr;
} dos__sp_ctrl_block;

typedef struct {
    int rcount;
    dos__sp_ctrl_block *ctrl;
    dos_dtor_callback dtor;
} dos__sp_header;

#define DOS__GET_HEADER(p) ((dos__sp_header *)((char *)(p)-sizeof(dos__sp_header)))
#define dos__ctrlcast(p) ((dos__sp_ctrl_block*)p)

int dos_use_count(void *wptr) {
    return dos__ctrlcast(wptr)->strong_use_count;
}

static void dos__default_dtor(void *user) {
    // do nothing
}

void dos_set_shared_dtor(void *ptr, dos_dtor_callback cb) {
    dos__sp_header *hdr = DOS__GET_HEADER(ptr);
    hdr->dtor = cb;
}

void *dos_shared_malloc(size_t size) {
    void *ptr = DOS_MALLOC(size+sizeof(dos__sp_header));
    dos__sp_header *hdr = (dos__sp_header*)ptr;
    hdr->dtor = dos__default_dtor;
    hdr->rcount = 1;
    hdr->ctrl = NULL;
    return (char *)ptr+sizeof(dos__sp_header);
}

void *dos_share(void *ptr) {
    dos__sp_header *hdr = DOS__GET_HEADER(ptr);
    __atomic_fetch_add(&hdr->rcount, 1, __ATOMIC_RELAXED);
    if (hdr->ctrl) hdr->ctrl->strong_use_count = hdr->rcount;
    return ptr;
}

void *dos_weak_share(void *ptr) {
    dos__sp_header *hdr = DOS__GET_HEADER(ptr);
    if (!hdr->ctrl)  {
        hdr->ctrl = dos_shared_malloc(sizeof(dos__sp_ctrl_block));
        hdr->ctrl->strong_use_count = 1;
        hdr->ctrl->sp_hdr = hdr;
    }
    return dos_share(hdr->ctrl);
}

void dos_weak_free(void *wptr) {
    dos_shared_free(wptr);
}

#define dos__vcast(p) (*(void**)p)


void *dos_lock(void *wptr) {
    if ((dos__ctrlcast(wptr)->strong_use_count > 0)) {
        return dos__ctrlcast(wptr)->sp_hdr+sizeof(dos__sp_header);
    } else return 0;
}

void dos_shared_free(void *ptr) {
    dos__sp_header *hdr = DOS__GET_HEADER(dos__vcast(ptr));
    __atomic_fetch_sub(&hdr->rcount, 1, __ATOMIC_ACQ_REL);
    if (hdr->ctrl) hdr->ctrl->strong_use_count = hdr->rcount;
    if (hdr->rcount == 0) { (hdr->dtor)(ptr); DOS_FREE(hdr);  }  
    dos__vcast(ptr) = NULL;
}

#endif // DOS_SHARED_PTR_IMPLEMENTATION