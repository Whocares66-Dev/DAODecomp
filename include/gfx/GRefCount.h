#ifndef INC_GREFCOUNT_H
#define INC_GREFCOUNT_H

#include "GTypes.h"
#include "GMemory.h"

template <class C> class GRefCountBase;
class GRefCountBaseImpl;
class GRefCountImpl;

template <class C> class GWeakPtr;
class GWeakPtrProxy;

#define GFC_REFCOUNT_KEY1 0x56471E89
#define GFC_REFCOUNT_KEY2 0x9FE1234A

#define GFC_REFCOUNT_NORMAL 0x00000000
#define GFC_REFCOUNT_THREADSAFE 0x00000001

// A pair of reference-count functions; the exe has three static tables
// (null, normal 0x00418F60/0x00418F70, thread-safe 0x00419120/0x00419130).
class GRefCountImpl
{
  public:
    void(GFASTCALL *pAddRef)(GRefCountBaseImpl *pbase);
    void(GFASTCALL *pRelease)(GRefCountBaseImpl *pbase, UInt flags);
};

// The exe's layout: vptr, RefCount +4, pRefCountImpl +8, pWeakProxy +0xC =
// 0x10; vftable 1 slot (destructor). pRefCountImpl points at one of the null,
// normal and thread-safe tables in GRefCount.cpp.
class GRefCountBaseImpl
{
  public:
    volatile SInt RefCount;
    GRefCountImpl *pRefCountImpl;

    mutable GWeakPtrProxy *pWeakProxy;

    GEXPORT GRefCountBaseImpl();                                                         // 0x00418F90
    GEXPORT GRefCountBaseImpl(GRefCountImpl *pnormalImpl, GRefCountImpl *pnullImpl = 0); // 0x00418FD0

    GEXPORT virtual ~GRefCountBaseImpl(); // 0x00419020

    GINLINE void AddRef()
    {
        pRefCountImpl->pAddRef(this);
    }
    GINLINE void Release(UInt flags = 0)
    {
        pRefCountImpl->pRelease(this, flags);
    }
    GEXPORT bool SetRefCountMode(UInt mode); // 0x00419040

    GWeakPtrProxy *CreateWeakProxy() const; // 0x00419080

    SInt GetRefCount() const
    {
        return RefCount;
    }

    GINLINE static void InitNewRefCountMem(GRefCountBaseImpl *pmem)
    {
        pmem->RefCount = GFC_REFCOUNT_KEY1;
        pmem->pRefCountImpl = (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2);
    }

    void operator=(const GRefCountBaseImpl &)
    {
    }

#ifdef GFC_BUILD_DEFINE_NEW
#ifdef GFC_DEFINE_NEW
#undef new
#endif
#endif

#define GFC_REFCOUNTALLOC_INIT_MEM(class_name, p)                                                                      \
    do                                                                                                                 \
    {                                                                                                                  \
        if (p)                                                                                                         \
            InitNewRefCountMem((class_name *)(p));                                                                     \
    } while (0)

    GFC_MEMORY_REDEFINE_NEW_IMPL(GRefCountBaseImpl, GFC_REFCOUNTALLOC_INIT_MEM)

#ifdef GFC_DEFINE_NEW
#define new GFC_DEFINE_NEW
#endif
};

template <class C> class GRefCountBase : public GRefCountBaseImpl
{
  public:
    GINLINE GRefCountBase() : GRefCountBaseImpl()
    {
    }
    GINLINE GRefCountBase(GRefCountImpl *pnormalImpl, GRefCountImpl *pnullImpl = 0)
        : GRefCountBaseImpl(pnormalImpl, pnullImpl)
    {
    }
};

template <class C> class GPtr
{
  protected:
    C *pObject;

  public:
    GINLINE GPtr() : pObject(0)
    {
    }
    enum AdoptRef
    {
        Adopt
    };
    GINLINE GPtr(C *pobj, AdoptRef) : pObject(pobj)
    {
    }
    GINLINE GPtr(C &robj)
    {
        pObject = &robj;
    }
    GINLINE GPtr(C *pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    GINLINE GPtr(const GPtr<C> &src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }

    template <class R> GINLINE GPtr(GPtr<R> &src)
    {
        if (src)
            src->AddRef();
        pObject = src;
    }

    GINLINE ~GPtr()
    {
        if (pObject)
            pObject->Release();
    }

    GINLINE bool operator==(const GPtr &other) const
    {
        return pObject == other.pObject;
    }
    GINLINE bool operator!=(const GPtr &other) const
    {
        return pObject != other.pObject;
    }

    GINLINE bool operator==(const C *pother) const
    {
        return pObject == pother;
    }
    GINLINE bool operator!=(const C *pother) const
    {
        return pObject != pother;
    }
    GINLINE bool operator==(C *pother) const
    {
        return pObject == pother;
    }
    GINLINE bool operator!=(C *pother) const
    {
        return pObject != pother;
    }

    GINLINE bool operator<(const GPtr &other) const
    {
        return pObject < other.pObject;
    }

    template <class R> GINLINE const GPtr<C> &operator=(const GPtr<R> &src)
    {
        if (src)
            src->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src;
        return *this;
    }

    GINLINE const GPtr<C> &operator=(const GPtr<C> &src)
    {
        if (src)
            src->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src;
        return *this;
    }

    GINLINE const GPtr<C> &operator=(C *psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }
    GINLINE const GPtr<C> &operator=(C &src)
    {
        if (pObject)
            pObject->Release();
        pObject = &src;
        return *this;
    }

    template <class R> GINLINE GPtr<C> &SetPtr(const GPtr<R> &src)
    {
        if (src)
            src->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src;
        return *this;
    }

    GINLINE GPtr<C> &SetPtr(const GPtr<C> &src)
    {
        if (src)
            src->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src;
        return *this;
    }

    GINLINE GPtr<C> &SetPtr(C *psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }
    // Take ownership of an existing reference, including a null result.
    GINLINE GPtr<C> &AdoptPtr(C *psrc)
    {
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }

    GINLINE void NullWithoutRelease()
    {
        pObject = 0;
    }

    GINLINE void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }

    GINLINE C *&GetRawRef()
    {
        return pObject;
    }

    GINLINE C *GetPtr() const
    {
        return pObject;
    }
    GINLINE C &operator*() const
    {
        return *pObject;
    }
    GINLINE C *operator->() const
    {
        return pObject;
    }

    GINLINE operator C *() const
    {
        return pObject;
    }
};

class GWeakPtrProxy : public GNewOverrideBase
{
  public:
    GWeakPtrProxy() : RefCount(1), Alive(1)
    {
    }

    GINLINE bool IsAlive() const
    {
        return Alive;
    }

    GINLINE void NotifyObjectDied()
    {
        Alive = 0;
    }

    GINLINE void AddRef()
    {
        RefCount++;
    }
    GINLINE void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }

  private:
    GWeakPtrProxy(const GWeakPtrProxy &wArg)
    {
        GUNUSED(wArg);
    }
    void operator=(const GWeakPtrProxy &wArg)
    {
        GUNUSED(wArg);
    }

    SInt RefCount;
    bool Alive;
};

template <class C> class GWeakPtr
{
  public:
    GWeakPtr() : pObject(0)
    {
    }

    GINLINE GWeakPtr(C *ptr)
    {
        operator=(ptr);
    }

    GINLINE GWeakPtr(const GPtr<C> &ptr)
    {
        operator=(ptr.GetPtr());
    }

    GINLINE void operator=(C *ptr)
    {
        pObject = ptr;
        if (pObject)
        {
            pProxy.AdoptPtr(pObject->CreateWeakProxy());
        }
        else
            pProxy = 0;
    }

    GINLINE void operator=(const GPtr<C> &ptr)
    {
        operator=(ptr.GetPtr());
    }

    operator GPtr<C>();

    GINLINE bool operator==(C *ptr)
    {
        CheckProxy();
        return pObject == ptr;
    }
    GINLINE bool operator==(const GPtr<C> &ptr)
    {
        CheckProxy();
        return pObject == ptr.GetPtr();
    }

  private:
    GINLINE void CheckProxy()
    {
        if (pObject)
        {

            if (!pProxy->IsAlive())
            {

                pProxy = 0;
                pObject = 0;
            }
        }
    }

    GPtr<GWeakPtrProxy> pProxy;
    C *pObject;
};

template <class C> inline GWeakPtr<C>::operator GPtr<C>()
{
    CheckProxy();
    return GPtr<C>(pObject);
}

#endif
