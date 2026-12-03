// BismIllahIRRahmaanIRRaheem
/* core threading header - thread and mutex macros */

#ifndef SC_CORE_THREADING_H
#define SC_CORE_THREADING_H
#include <core/core.h>
#include <thread>
#include <mutex>
#include <new>
/* engine rule: lock during writes only - reads stay unlocked */
#define SC_THREAD std::thread
#define SC_MUTEX std::mutex
// for a mutex living in memory from sc_alloc (no constructor was run on it)
#define SC_MUTEX_CREATE(apMutex) (new (apMutex) std::mutex)
#define SC_MUTEX_DESTROY(apMutex) ((apMutex)->~mutex())
#define SC_UNIQUE_LOCK std::unique_lock<std::mutex>
// locks aMutex until the end of the current scope (one per scope - use SC_WRITE_LOCK_NAMED for more)
#define SC_WRITE_LOCK(aMutex) SC_UNIQUE_LOCK h_WriteLock(aMutex)
// same as SC_WRITE_LOCK, but with a name so a scope can hold several locks or unlock one early
#define SC_WRITE_LOCK_NAMED(aName, aMutex) SC_UNIQUE_LOCK aName(aMutex)
// releases a lock made by SC_WRITE_LOCK before the end of its scope
#define SC_WRITE_UNLOCK() h_WriteLock.unlock()
#define SC_TRY_LOCK(aMutex) (aMutex).try_lock()
#define SC_UNLOCK(aMutex) (aMutex).unlock()
#endif // !SC_CORE_THREADING_H