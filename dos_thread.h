#ifndef INCLUDE_DOS_THREAD_H
#define INCLUDE_DOS_THREAD_H

#ifndef DOS_ASSERT
#include <assert.h>
#define DOS_ASSERT(x) assert(x);
#endif

#ifdef _WIN32
#include <windows.h>
#define DOS_THREAD_CALL WINAPI
#define DOS_THREAD_STATUS(x) (DWORD)(x)
typedef DWORD dos_thread_status;
#else
#include <pthread.h>
#define DOS_THREAD_CALL
typedef void *dos_thread_status;
typedef void
#endif

#define DOS_THREAD_STATUS_CAST(x) (dos_thread_status)(x)

#if (__STDC_VERSION >= 20112l)
#define DOS_THREAD_LOCAL _Thread_local
#define DOS_ATOMIC _Atomic
#elif defined(_WIN32)
#define DOS_THREAD_LOCAL __declspec(thread)
#define DOS_ATOMIC 
#else
#error "DOS_THREAD_LOCAL cannot be implemented"
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
#ifdef _WIN32
    HANDLE raw; // raw handle to Windows thread
#endif
} dos_thread;

typedef dos_thread_status (*dos_thread_exec_fn)(void *user);

extern void dos_thread_init(dos_thread *thread, dos_thread_exec_fn exec_fn, void *user);

// sleep for ms
extern void dos_sleep(int ms);

// join thread with the main thread
extern void dos_thread_join(dos_thread *thread, dos_thread_status status);

#ifdef __cplusplus
}
#endif

#endif // INCLUDE_DOS_THREAD_H

#ifdef DOS_THREAD_IMPLEMENTATION

extern void dos_thread_init(dos_thread *thread, dos_thread_exec_fn exec_fn, void *user) 
{
    DOS_ASSERT(thread != NULL);
    DOS_ASSERT(exec_fn != NULL);
    
#ifdef _WIN32
    thread->raw = CreateThread(NULL, 0, exec_fn, user, 0, NULL);
#endif
}

extern void dos_thread_join(dos_thread *thread, dos_thread_status *status) 
{
#ifdef _WIN32 
    WaitForSingleObject(thread->raw, INFINITE);
    if (status) 
        GetExitCodeThread(thread->raw, status);
    CloseHandle(thread->raw);
#endif
}

extern void dos_sleep(int ms) 
{
#ifdef _WIN32
    Sleep(ms);
#endif
}

#endif // DOS_THREAD_IMPLEMENTATION