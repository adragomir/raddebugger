// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef OS_CORE_MAC_H
#define OS_CORE_MAC_H

////////////////////////////////
//~ rjf: Includes

#define _GNU_SOURCE
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/random.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/uio.h>
#include <sys/syslimits.h>
#include <copyfile.h>
#include <time.h>
#include <unistd.h>
#include <libproc.h>
#include <sys/proc_info.h>
#define __DISPATCH_INDIRECT__
#define OS_OBJECT_USE_OBJC_RETAIN_RELEASE 0
#include <dispatch/base.h>
#include <dispatch/time.h>
#include <dispatch/object.h>
#include <dispatch/semaphore.h>

// pid_t gettid(void);
// int pthread_setname_np(pthread_t thread, const char *name);
// int pthread_getname_np(pthread_t thread, char *name, size_t size);

typedef struct tm tm;
typedef struct timespec timespec;

typedef struct os_mac_barrier_t os_mac_barrier_t;
struct os_mac_barrier_t
{
    int needed;
    int called;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
};

internal int _os_mac_barrier_init(os_mac_barrier_t *barrier,int needed);
internal int _os_mac_barrier_destroy(os_mac_barrier_t *barrier);
internal int _os_mac_barrier_wait(os_mac_barrier_t *barrier);

////////////////////////////////
//~ rjf: File Iterator

typedef struct OS_MAC_FileIter OS_MAC_FileIter;
struct OS_MAC_FileIter
{
  DIR *dir;
  struct dirent *dp;
  String8 path;
};
StaticAssert(sizeof(Member(OS_FileIter, memory)) >= sizeof(OS_MAC_FileIter), os_mac_file_iter_size_check);

////////////////////////////////
//~ rjf: Safe Call Handler Chain

typedef struct OS_MAC_SafeCallChain OS_MAC_SafeCallChain;
struct OS_MAC_SafeCallChain
{
  OS_MAC_SafeCallChain *next;
  ThreadEntryPointFunctionType *fail_handler;
  void *ptr;
};

////////////////////////////////
//~ rjf: Entities

typedef enum OS_MAC_EntityKind
{
  OS_MAC_EntityKind_Thread,
  OS_MAC_EntityKind_Mutex,
  OS_MAC_EntityKind_RWMutex,
  OS_MAC_EntityKind_ConditionVariable,
  OS_MAC_EntityKind_Barrier,
}
OS_MAC_EntityKind;

typedef struct OS_MAC_Entity OS_MAC_Entity;
struct OS_MAC_Entity
{
  OS_MAC_Entity *next;
  OS_MAC_EntityKind kind;
  union
  {
    struct
    {
      pthread_t handle;
      ThreadEntryPointFunctionType *func;
      void *ptr;
    } thread;
    pthread_mutex_t mutex_handle;
    pthread_rwlock_t rwmutex_handle;
    struct
    {
      pthread_cond_t cond_handle;
      pthread_mutex_t rwlock_mutex_handle;
    } cv;
    os_mac_barrier_t barrier;
  };
};

////////////////////////////////
//~ rjf: State

typedef struct OS_MAC_State OS_MAC_State;
struct OS_MAC_State
{
  Arena *arena;
  OS_SystemInfo system_info;
  OS_ProcessInfo process_info;
  pthread_mutex_t entity_mutex;
  Arena *entity_arena;
  OS_MAC_Entity *entity_free;
};

////////////////////////////////
//~ rjf: Globals

global OS_MAC_State os_mac_state = {0};
thread_static OS_MAC_SafeCallChain *os_mac_safe_call_chain = 0;

////////////////////////////////
//~ rjf: Helpers

internal DateTime os_mac_date_time_from_tm(tm in, U32 msec);
internal tm os_mac_tm_from_date_time(DateTime dt);
internal timespec os_mac_timespec_from_date_time(DateTime dt);
internal DenseTime os_mac_dense_time_from_timespec(timespec in);
internal FileProperties os_mac_file_properties_from_stat(struct stat *s);
internal void os_mac_safe_call_sig_handler(int x);

////////////////////////////////
//~ rjf: Entities

internal OS_MAC_Entity *os_mac_entity_alloc(OS_MAC_EntityKind kind);
internal void os_mac_entity_release(OS_MAC_Entity *entity);

////////////////////////////////
//~ rjf: Thread Entry Point

internal void *os_mac_thread_entry_point(void *ptr);

#endif // OS_CORE_LINUX_H
