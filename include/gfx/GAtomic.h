#ifndef INC_GATOMIC_H
#define INC_GATOMIC_H

#include "GTypes.h"

#if defined(GFC_OS_WIN32) || defined(GFC_OS_WINCE)
#include <windows.h>
#elif defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
#include <xtl.h>

#elif defined(GFC_OS_PS3)
#include <sys/synchronization.h>
#include <pthread.h>

#elif defined(GFC_OS_WII)
#include <revolution/os.h>

#elif defined(GFC_OS_SYMBIAN)

#elif defined(GFC_CC_RENESAS)

#elif defined(GFC_OS_PSP)

#else
#include <pthread.h>
#endif

template <class C> class GAtomicOps;
template <class T> class GAtomicInt;
template <class T> class GAtomicPtr;

class GLock;

struct GAtomicOpsRawBase
{
#if defined(GFC_NO_THREADSUPPORT) || defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX)

    struct FullSync
    {
        inline FullSync()
        {
        }
    };
    struct AcquireSync
    {
        inline AcquireSync()
        {
        }
    };
    struct ReleaseSync
    {
        inline ReleaseSync()
        {
        }
    };

#elif defined(GFC_OS_XBOX360)

    struct AcquireSync
    {
        inline AcquireSync()
        {
        }
        ~AcquireSync()
        {
            __lwsync();
        }
    };
    struct ReleaseSync
    {
        inline ReleaseSync()
        {
            __lwsync();
        }
        ~ReleaseSync()
        {
        }
    };

    struct FullSync
    {
        inline FullSync()
        {
            __lwsync();
        }
        ~FullSync()
        {
            __lwsync();
        }
    };

#elif defined(GFC_CPU_PPC64) || defined(GFC_CPU_PPC)
    struct FullSync
    {
        inline FullSync()
        {
            asm volatile("sync\n");
        }
        ~FullSync()
        {
            asm volatile("isync\n");
        }
    };
    struct AcquireSync
    {
        inline AcquireSync()
        {
        }
        ~AcquireSync()
        {
            asm volatile("isync\n");
        }
    };
    struct ReleaseSync
    {
        inline ReleaseSync()
        {
            asm volatile("sync\n");
        }
    };

#elif defined(GFC_CC_GNU) && (__GNUC__ >= 4)

    struct FullSync
    {
        inline FullSync()
        {
        }
    };
    struct AcquireSync
    {
        inline AcquireSync()
        {
        }
    };
    struct ReleaseSync
    {
        inline ReleaseSync()
        {
        }
    };
#endif
};

struct GAtomicOpsRaw_4ByteImpl : public GAtomicOpsRawBase
{
#if defined(GFC_NO_THREADSUPPORT)

    typedef UInt32 T;

#elif defined(GFC_OS_WIN32) || defined(GFC_OS_WINCE) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)

    typedef LONG T;
#if defined(GFC_CC_MSVC) && (GFC_CC_MSVC < 1300)
    typedef T *InterlockTPtr;
    typedef LPVOID ET;
    typedef ET *InterlockETPtr;
#else
    typedef volatile T *InterlockTPtr;
    typedef T ET;
    typedef InterlockTPtr InterlockETPtr;
#endif
    inline static T Exchange_NoSync(volatile T *pArg, T valArg)
    {
        return InterlockedExchange((InterlockTPtr)pArg, valArg);
    }
    inline static T ExchangeAdd_NoSync(volatile T *pArg, T valArg)
    {
        return InterlockedExchangeAdd((InterlockTPtr)pArg, valArg);
    }
    inline static bool CompareAndSet_NoSync(volatile T *pArg, T cArg, T valArg)
    {
        return InterlockedCompareExchange((InterlockETPtr)pArg, (ET)valArg, (ET)cArg) == (ET)cArg;
    }

#elif defined(GFC_CPU_PPC64) || defined(GFC_CPU_PPC)
    typedef UInt32 T;
#ifdef GFC_CC_MWERKS
    static inline UInt32 Exchange_NoSync(volatile register UInt32 *i, register UInt32 j)
    {
        register UInt32 ret;
        asm {
            @L1: lwarx ret,0,i
            stwcx. j,0,i
            bne- @L1
        }
        ;

        return ret;
    }

    static inline UInt32 ExchangeAdd_NoSync(volatile register UInt32 *i, register UInt32 j)
    {
        register UInt32 tmp, ret;

        asm {
            @L1: lwarx ret,0,i
            add tmp,ret,j
            stwcx. tmp,0,i
            bne- @L1
        }
        ;

        return ret;
    }

    static inline bool CompareAndSet_NoSync(volatile register UInt32 *i, register UInt32 c, register UInt32 value)
    {
        register UInt32 ret;

        asm {
            @L1: lwarx ret,0,i
            cmpw 0,ret,c
            mfcr ret
            bne- @L2
            stwcx. value,0,i
            bne- @L1
            @L2:
        }
        ;

        return (ret & 0x20000000) ? 1 : 0;
    }
#elif defined(GFC_CC_SNC)
    static inline UInt32 Exchange_NoSync(volatile register UInt32 *i, register UInt32 j)
    {
        return __builtin_cellAtomicStore32((unsigned int *)i, j);
    }

    static inline UInt32 ExchangeAdd_NoSync(volatile register UInt32 *i, register UInt32 j)
    {
        return __builtin_cellAtomicAdd32((unsigned int *)i, j);
    }

    static inline bool CompareAndSet_NoSync(volatile register UInt32 *i, register UInt32 c, register UInt32 value)
    {
        return (c == __builtin_cellAtomicCompareAndSwap32((unsigned int *)i, c, value));
    }

#else
    static inline UInt32 Exchange_NoSync(volatile UInt32 *i, UInt32 j)
    {
        UInt32 ret;

        asm volatile("1:\n\t"
                     "lwarx  %[r],0,%[i]\n\t"
                     "stwcx. %[j],0,%[i]\n\t"
                     "bne-   1b\n"
                     : "+m"(*i), [r] "=&b"(ret)
                     : [i] "b"(i), [j] "b"(j)
                     : "cc");

        return ret;
    }

    static inline UInt32 ExchangeAdd_NoSync(volatile UInt32 *i, UInt32 j)
    {
        UInt32 dummy, ret;

        asm volatile("1:\n\t"
                     "lwarx  %[r],0,%[i]\n\t"
                     "add    %[o],%[r],%[j]\n\t"
                     "stwcx. %[o],0,%[i]\n\t"
                     "bne-   1b\n"
                     : "+m"(*i), [r] "=&b"(ret), [o] "=&r"(dummy)
                     : [i] "b"(i), [j] "b"(j)
                     : "cc");

        return ret;
    }

    static inline bool CompareAndSet_NoSync(volatile UInt32 *i, UInt32 c, UInt32 value)
    {
        UInt32 ret;

        asm volatile("1:\n\t"
                     "lwarx  %[r],0,%[i]\n\t"
                     "cmpw   0,%[r],%[cmp]\n\t"
                     "mfcr   %[r]\n\t"
                     "bne-   2f\n\t"
                     "stwcx. %[val],0,%[i]\n\t"
                     "bne-   1b\n\t"
                     "2:\n"
                     : "+m"(*i), [r] "=&b"(ret)
                     : [i] "b"(i), [cmp] "b"(c), [val] "b"(value)
                     : "cc");

        return (ret & 0x20000000) ? 1 : 0;
    }

#endif
#elif defined(GFC_CC_GNU) && (__GNUC__ >= 4 && __GNUC_MINOR__ >= 1)

    typedef UInt32 T;

    static inline T Exchange_NoSync(volatile T *i, T j)
    {
        T v;
        do
        {
            v = *i;
        } while (!__sync_bool_compare_and_swap(i, v, j));
        return v;
    }

    static inline T ExchangeAdd_NoSync(volatile T *i, T j)
    {
        return __sync_fetch_and_add(i, j);
    }

    static inline bool CompareAndSet_NoSync(volatile T *i, T c, T value)
    {
        return __sync_bool_compare_and_swap(i, c, value);
    }

#endif
};

struct GAtomicOpsRaw_8ByteImpl : public GAtomicOpsRawBase
{
#if !defined(GFC_64BIT_POINTERS) || defined(GFC_NO_THREADSUPPORT)

    typedef UInt64 T;

#elif defined(GFC_OS_WIN32)

    typedef LONG64 T;
    typedef volatile T *InterlockTPtr;
    inline static T Exchange_NoSync(volatile T *p, T val)
    {
        return InterlockedExchange64((InterlockTPtr)p, val);
    }
    inline static T ExchangeAdd_NoSync(volatile T *p, T val)
    {
        return InterlockedExchangeAdd64((InterlockTPtr)p, val);
    }
    inline static bool CompareAndSet_NoSync(volatile T *p, T c, T val)
    {
        return InterlockedCompareExchange64((InterlockTPtr)p, val, c) == c;
    }

#elif defined(GFC_CPU_PPC64)

    typedef UInt64 T;

    static inline UInt64 Exchange_NoSync(volatile UInt64 *i, UInt64 j)
    {
        UInt64 dummy, ret;

        asm volatile("1:\n\t"
                     "ldarx  %[r],0,%[i]\n\t"
                     "mr     %[o],%[j]\n\t"
                     "stdcx. %[o],0,%[i]\n\t"
                     "bne-   1b\n"
                     : "+m"(*i), [r] "=&b"(ret), [o] "=&r"(dummy)
                     : [i] "b"(i), [j] "b"(j)
                     : "cc");

        return ret;
    }

    static inline UInt64 ExchangeAdd_NoSync(volatile UInt64 *i, UInt64 j)
    {
        UInt64 dummy, ret;

        asm volatile("1:\n\t"
                     "ldarx  %[r],0,%[i]\n\t"
                     "add    %[o],%[r],%[j]\n\t"
                     "stdcx. %[o],0,%[i]\n\t"
                     "bne-   1b\n"
                     : "+m"(*i), [r] "=&b"(ret), [o] "=&r"(dummy)
                     : [i] "b"(i), [j] "b"(j)
                     : "cc");

        return ret;
    }

    static inline bool CompareAndSet_NoSync(volatile UInt64 *i, UInt64 c, UInt64 value)
    {
        UInt64 ret, dummy;

        asm volatile("1:\n\t"
                     "ldarx  %[r],0,%[i]\n\t"
                     "cmpw   0,%[r],%[cmp]\n\t"
                     "mfcr   %[r]\n\t"
                     "bne-   2f\n\t"
                     "stdcx. %[val],0,%[i]\n\t"
                     "bne-   1b\n\t"
                     "2:\n"
                     : "+m"(*i), [r] "=&b"(ret), [o] "=&r"(dummy)
                     : [i] "b"(i), [cmp] "b"(c), [val] "b"(value)
                     : "cc");

        return (ret & 0x20000000) ? 1 : 0;
    }

#elif defined(GFC_CC_GNU) && (__GNUC__ >= 4 && __GNUC_MINOR__ >= 1)

    typedef UInt64 T;

    static inline T Exchange_NoSync(volatile T *i, T j)
    {
        T v;
        do
        {
            v = *i;
        } while (!__sync_bool_compare_and_swap(i, v, j));
        return v;
    }

    static inline T ExchangeAdd_NoSync(volatile T *i, T j)
    {
        return __sync_fetch_and_add(i, j);
    }

    static inline bool CompareAndSet_NoSync(volatile T *i, T c, T value)
    {
        return __sync_bool_compare_and_swap(i, c, value);
    }

#endif
};

template <class O> struct GAtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync O_FullSync;
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;

#ifdef GFC_NO_THREADSUPPORT

    inline static O_T Exchange_NoSync(volatile O_T *p, O_T val)
    {
        O_T old = *p;
        *p = val;
        return old;
    }

    inline static O_T ExchangeAdd_NoSync(volatile O_T *p, O_T val)
    {
        O_T old = *p;
        *p += val;
        return old;
    }

    inline static bool CompareAndSet_NoSync(volatile O_T *p, O_T c, O_T val)
    {
        if (*p == c)
        {
            *p = val;
            return 1;
        }
        return 0;
    }

#endif

    inline static O_T Exchange_Sync(volatile O_T *p, O_T val)
    {
        O_FullSync sync;
        GUNUSED(sync);
        return Exchange_NoSync(p, val);
    }
    inline static O_T Exchange_Release(volatile O_T *p, O_T val)
    {
        O_ReleaseSync sync;
        GUNUSED(sync);
        return Exchange_NoSync(p, val);
    }
    inline static O_T Exchange_Acquire(volatile O_T *p, O_T val)
    {
        O_AcquireSync sync;
        GUNUSED(sync);
        return Exchange_NoSync(p, val);
    }
    inline static O_T ExchangeAdd_Sync(volatile O_T *p, O_T val)
    {
        O_FullSync sync;
        GUNUSED(sync);
        return ExchangeAdd_NoSync(p, val);
    }
    inline static O_T ExchangeAdd_Release(volatile O_T *p, O_T val)
    {
        O_ReleaseSync sync;
        GUNUSED(sync);
        return ExchangeAdd_NoSync(p, val);
    }
    inline static O_T ExchangeAdd_Acquire(volatile O_T *p, O_T val)
    {
        O_AcquireSync sync;
        GUNUSED(sync);
        return ExchangeAdd_NoSync(p, val);
    }
    inline static bool CompareAndSet_Sync(volatile O_T *p, O_T c, O_T val)
    {
        O_FullSync sync;
        GUNUSED(sync);
        return CompareAndSet_NoSync(p, c, val);
    }
    inline static bool CompareAndSet_Release(volatile O_T *p, O_T c, O_T val)
    {
        O_ReleaseSync sync;
        GUNUSED(sync);
        return CompareAndSet_NoSync(p, c, val);
    }
    inline static bool CompareAndSet_Acquire(volatile O_T *p, O_T c, O_T val)
    {
        O_AcquireSync sync;
        GUNUSED(sync);
        return CompareAndSet_NoSync(p, c, val);
    }

#ifdef GFC_CPU_X86

    inline static void Store_Release(volatile O_T *p, O_T val)
    {
        Exchange_Release(p, val);
    }
#else
    inline static void Store_Release(volatile O_T *p, O_T val)
    {
        O_ReleaseSync sync;
        GUNUSED(sync);
        *p = val;
    }
#endif
    inline static O_T Load_Acquire(const volatile O_T *p)
    {
        O_AcquireSync sync;
        GUNUSED(sync);
        return *p;
    }
};

template <int size> struct GAtomicOpsRaw : public GAtomicOpsRawBase
{
};

template <> struct GAtomicOpsRaw<4> : public GAtomicOpsRaw_DefImpl<GAtomicOpsRaw_4ByteImpl>
{

    GAtomicOpsRaw()
    {
        GCOMPILER_ASSERT(sizeof(GAtomicOpsRaw_DefImpl<GAtomicOpsRaw_4ByteImpl>::T) == 4);
    }
};
template <> struct GAtomicOpsRaw<8> : public GAtomicOpsRaw_DefImpl<GAtomicOpsRaw_8ByteImpl>
{
    GAtomicOpsRaw()
    {
        GCOMPILER_ASSERT(sizeof(GAtomicOpsRaw_DefImpl<GAtomicOpsRaw_8ByteImpl>::T) == 8);
    }
};

template <class C> class GAtomicOps
{
    typedef GAtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile typename Ops::T *PT;

    union C2T_union {
        C c;
        T t;
    };

  public:
    inline static C Exchange_Sync(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::Exchange_Sync((PT)p, u.t);
        return u.c;
    }
    inline static C Exchange_Release(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::Exchange_Release((PT)p, u.t);
        return u.c;
    }
    inline static C Exchange_Acquire(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::Exchange_Acquire((PT)p, u.t);
        return u.c;
    }
    inline static C Exchange_NoSync(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::Exchange_NoSync((PT)p, u.t);
        return u.c;
    }
    inline static C ExchangeAdd_Sync(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_Sync((PT)p, u.t);
        return u.c;
    }
    inline static C ExchangeAdd_Release(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_Release((PT)p, u.t);
        return u.c;
    }
    inline static C ExchangeAdd_Acquire(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_Acquire((PT)p, u.t);
        return u.c;
    }
    inline static C ExchangeAdd_NoSync(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
    inline static bool CompareAndSet_Sync(volatile C *p, C c, C val)
    {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_Sync((PT)p, cu.t, u.t);
    }
    inline static bool CompareAndSet_Release(volatile C *p, C c, C val)
    {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_Release((PT)p, cu.t, u.t);
    }
    inline static bool CompareAndSet_Acquire(volatile C *p, C c, C val)
    {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_Acquire((PT)p, cu.t, u.t);
    }
    inline static bool CompareAndSet_NoSync(volatile C *p, C c, C val)
    {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_NoSync((PT)p, cu.t, u.t);
    }

    inline static void Store_Release(volatile C *p, C val)
    {
        C2T_union u;
        u.c = val;
        Ops::Store_Release((PT)p, u.t);
    }
    inline static C Load_Acquire(const volatile C *p)
    {
        C2T_union u;
        u.t = Ops::Load_Acquire((PT)p);
        return u.c;
    }
};

template <class T> class GAtomicValueBase
{
  protected:
    typedef GAtomicOps<T> Ops;

  public:
    volatile T Value;

    inline GAtomicValueBase()
    {
    }
    explicit inline GAtomicValueBase(T val)
    {
        Ops::Store_Release(&Value, val);
    }

    inline operator T() const
    {
        return Value;
    }

    inline T Exchange_Sync(T val)
    {
        return Ops::Exchange_Sync(&Value, val);
    }
    inline T Exchange_Release(T val)
    {
        return Ops::Exchange_Release(&Value, val);
    }
    inline T Exchange_Acquire(T val)
    {
        return Ops::Exchange_Acquire(&Value, val);
    }
    inline T Exchange_NoSync(T val)
    {
        return Ops::Exchange_NoSync(&Value, val);
    }
    inline bool CompareAndSet_Sync(T c, T val)
    {
        return Ops::CompareAndSet_Sync(&Value, c, val);
    }
    inline bool CompareAndSet_Release(T c, T val)
    {
        return Ops::CompareAndSet_Release(&Value, c, val);
    }
    inline bool CompareAndSet_Acquire(T c, T val)
    {
        return Ops::CompareAndSet_Acquire(&Value, c, val);
    }
    inline bool CompareAndSet_NoSync(T c, T val)
    {
        return Ops::CompareAndSet_NoSync(&Value, c, val);
    }

    inline void Store_Release(T val)
    {
        Ops::Store_Release(&Value, val);
    }
    inline T Load_Acquire() const
    {
        return Ops::Load_Acquire(&Value);
    }
};

template <class T> class GAtomicPtr : public GAtomicValueBase<T *>
{
    typedef typename GAtomicValueBase<T *>::Ops Ops;

  public:
    inline GAtomicPtr() : GAtomicValueBase<T *>()
    {
        this->Value = 0;
    }
    explicit inline GAtomicPtr(T *val) : GAtomicValueBase<T *>(val)
    {
    }

    inline T *operator->() const
    {
        return this->Load_Acquire();
    }

    inline operator T *() const
    {
        return this->Load_Acquire();
    }

    template <class I> inline T *ExchangeAdd_Sync(I incr)
    {
        return Ops::ExchangeAdd_Sync(&this->Value, ((T *)0) + incr);
    }
    template <class I> inline T *ExchangeAdd_Release(I incr)
    {
        return Ops::ExchangeAdd_Release(&this->Value, ((T *)0) + incr);
    }
    template <class I> inline T *ExchangeAdd_Acquire(I incr)
    {
        return Ops::ExchangeAdd_Acquire(&this->Value, ((T *)0) + incr);
    }
    template <class I> inline T *ExchangeAdd_NoSync(I incr)
    {
        return Ops::ExchangeAdd_NoSync(&this->Value, ((T *)0) + incr);
    }

    inline T *operator=(T *val)
    {
        Store_Release(val);
        return val;
    }

    template <class I> inline T *operator+=(I val)
    {
        return ExchangeAdd_Sync(val) + val;
    }
    template <class I> inline T *operator-=(I val)
    {
        return operator+=(-val);
    }

    inline T *operator++()
    {
        return ExchangeAdd_Sync(1) + 1;
    }
    inline T *operator--()
    {
        return ExchangeAdd_Sync(-1) - 1;
    }
    inline T *operator++(int)
    {
        return ExchangeAdd_Sync(1);
    }
    inline T *operator--(int)
    {
        return ExchangeAdd_Sync(-1);
    }
};

template <class T> class GAtomicInt : public GAtomicValueBase<T>
{
    typedef typename GAtomicValueBase<T>::Ops Ops;

  public:
    inline GAtomicInt() : GAtomicValueBase<T>()
    {
    }
    explicit inline GAtomicInt(T val) : GAtomicValueBase<T>(val)
    {
    }

    inline T ExchangeAdd_Sync(T val)
    {
        return Ops::ExchangeAdd_Sync(&this->Value, val);
    }
    inline T ExchangeAdd_Release(T val)
    {
        return Ops::ExchangeAdd_Release(&this->Value, val);
    }
    inline T ExchangeAdd_Acquire(T val)
    {
        return Ops::ExchangeAdd_Acquire(&this->Value, val);
    }
    inline T ExchangeAdd_NoSync(T val)
    {
        return Ops::ExchangeAdd_NoSync(&this->Value, val);
    }

    inline void Increment_Sync()
    {
        ExchangeAdd_Sync((T)1);
    }
    inline void Increment_Release()
    {
        ExchangeAdd_Release((T)1);
    }
    inline void Increment_Acquire()
    {
        ExchangeAdd_Acquire((T)1);
    }
    inline void Increment_NoSync()
    {
        ExchangeAdd_NoSync((T)1);
    }

    inline T operator=(T val)
    {
        Store_Release(val);
        return val;
    }
    inline T operator+=(T val)
    {
        return ExchangeAdd_Sync(val) + val;
    }
    inline T operator-=(T val)
    {
        return ExchangeAdd_Sync(0 - val) - val;
    }

    inline T operator++()
    {
        return ExchangeAdd_Sync((T)1) + 1;
    }
    inline T operator--()
    {
        return ExchangeAdd_Sync(((T)0) - 1) - 1;
    }
    inline T operator++(int)
    {
        return ExchangeAdd_Sync((T)1);
    }
    inline T operator--(int)
    {
        return ExchangeAdd_Sync(((T)0) - 1);
    }

    T operator&=(T arg)
    {
        T comp, newVal;
        do
        {
            comp = this->Value;
            newVal = comp & arg;
        } while (!CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator|=(T arg)
    {
        T comp, newVal;
        do
        {
            comp = this->Value;
            newVal = comp | arg;
        } while (!CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator^=(T arg)
    {
        T comp, newVal;
        do
        {
            comp = this->Value;
            newVal = comp ^ arg;
        } while (!CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator*=(T arg)
    {
        T comp, newVal;
        do
        {
            comp = this->Value;
            newVal = comp * arg;
        } while (!CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator/=(T arg)
    {
        T comp, newVal;
        do
        {
            comp = this->Value;
            newVal = comp / arg;
        } while (!CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator>>=(unsigned bits)
    {
        T comp, newVal;
        do
        {
            comp = this->Value;
            newVal = comp >> bits;
        } while (!CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator<<=(unsigned bits)
    {
        T comp, newVal;
        do
        {
            comp = this->Value;
            newVal = comp << bits;
        } while (!CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
};

// The exe's GLock is the fast x86 one: LockedThreadId, WaiterCount,
// hSemaphore, SpinMax, RecursiveLockCount = 0x14.
class GLock
{

    void operator delete(void *)
    {
    }

#if defined(GFC_NO_THREADSUPPORT)

  public:
    inline GLock()
    {
    }
    inline GLock(UInt)
    {
    }
    inline ~GLock()
    {
    }
    inline void Lock()
    {
    }
    inline void Unlock()
    {
    }

#elif defined(GFC_OS_WIN32) && (defined(GFC_CPU_X86) || defined(GFC_CPU_X86_64))

#define GFC_FAST_GLOCK

#if defined(GFC_FAST_GLOCK)
    GAtomicInt<DWORD> LockedThreadId;
    GAtomicInt<int> WaiterCount;
    volatile HANDLE hSemaphore;

    UInt SpinMax;
    UInt RecursiveLockCount;

    inline bool PerfLockImmediate(DWORD threadIdArg)
    {
        return LockedThreadId.CompareAndSet_Acquire(0, threadIdArg);
    }
    inline void WaiterPlus()
    {
        WaiterCount.ExchangeAdd_NoSync(1);
    }
    inline void WaiterMinus()
    {
        WaiterCount.ExchangeAdd_NoSync(-1);
    }

    void PerfLock(DWORD threadId);  // 0x0041A920
    void PerfUnlock();              // 0x0041A900
    void AllocateKernelSemaphore(); // 0x0041A8A0
    void SetSpinMax(UInt maxCount); // 0x0041A860
#else
    CRITICAL_SECTION cs;
#endif

  public:
    GLock(UInt spinCount = 0); // 0x0041A8E0
    ~GLock();                  // 0x0041A840

#if !defined(GFC_FAST_GLOCK)
    inline void Lock()
    {
        ::EnterCriticalSection(&cs);
    }
    inline void Unlock()
    {
        ::LeaveCriticalSection(&cs);
    }
#else
    void Lock();   // 0x0041A980
    void Unlock(); // 0x0041A9C0
#endif

#elif defined(GFC_OS_WINCE) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)

    CRITICAL_SECTION cs;

  public:
    GEXPORT GLock(UInt spinCount = 0);
    GEXPORT ~GLock();

    inline void Lock()
    {
        ::EnterCriticalSection(&cs);
    }
    inline void Unlock()
    {
        ::LeaveCriticalSection(&cs);
    }

#elif defined(GFC_OS_PS3)

    UByte mutex[sizeof(sys_lwmutex_t) + 4] __attribute__((aligned(4)));
    sys_lwmutex_t *pmutex;
    static sys_lwmutex_attribute_t LockAttr;

  public:
    static pthread_mutexattr_t RecursiveAttr;
    static bool RecursiveAttrInit;

    GLock(UInt dummy = 0)
    {
        pmutex = (sys_lwmutex_t *)(UPInt(&mutex) & 4 ? mutex + 4 : mutex);
        sys_lwmutex_create(pmutex, &LockAttr);
    }
    ~GLock()
    {
        sys_lwmutex_destroy(pmutex);
    }
    inline void Lock()
    {
        sys_lwmutex_lock(pmutex, SYS_NO_TIMEOUT);
    }
    inline void Unlock()
    {
        sys_lwmutex_unlock(pmutex);
    }

#elif defined(GFC_OS_WII)
    OSMutex mutex;

  public:
    GLock(UInt dummy = 0)
    {
        OSInitMutex(&mutex);
    }
    inline void Lock()
    {
        OSLockMutex(&mutex);
    }
    inline void Unlock()
    {
        OSUnlockMutex(&mutex);
    }

#else
    pthread_mutex_t mutex;

  public:
    static pthread_mutexattr_t RecursiveAttr;
    static bool RecursiveAttrInit;

    GLock(UInt dummy = 0)
    {
        if (!RecursiveAttrInit)
        {
            pthread_mutexattr_init(&RecursiveAttr);
            pthread_mutexattr_settype(&RecursiveAttr, PTHREAD_MUTEX_RECURSIVE);
            RecursiveAttrInit = 1;
        }
        pthread_mutex_init(&mutex, &RecursiveAttr);
    }
    ~GLock()
    {
        pthread_mutex_destroy(&mutex);
    }
    inline void Lock()
    {
        pthread_mutex_lock(&mutex);
    }
    inline void Unlock()
    {
        pthread_mutex_unlock(&mutex);
    }

#endif

  public:
    class Locker
    {
      public:
        GLock *pLock;
        inline Locker(GLock *lockArg)
        {
            pLock = lockArg;
            pLock->Lock();
        }
        inline ~Locker() // 0x00416D60 (out of line)
        {
            pLock->Unlock();
        }
    };
};

#endif
