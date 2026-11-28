#pragma once
#include "GRefCountBase.h"
#include "GFxLogBase.h"
#include "dao_vc8_intrin.h"

class GFxState;
class GFxSharedStateImpl;
struct Param;

#include "GFxSharedState.h"

class GFxLoaderImpl : public GRefCountBase<GFxLoaderImpl>, public GFxSharedState, public GFxLogBase<GFxLoaderImpl>
{
  public:
    template <class T> struct Ptr
    {
        T *p;
        __forceinline Ptr(T *value = 0) : p(value)
        {
        }
        __forceinline operator T *() const
        {
            return p;
        }
        __forceinline Ptr &operator=(T *value)
        {
            p = value;
            return *this;
        }
        ~Ptr() throw()
        {
            if (p)
                ((void(__fastcall *)(void *, int))((void ***)p)[2][1])(p, 0);
        }
    };
    struct Link
    {
        Link *next;
        Link *prev;
        __forceinline Link() : next(this), prev(this)
        {
        }
    };
    Ptr<GFxSharedStateImpl> unk1C;
    Ptr<GRefCountBaseImpl> unk20;
    // The constructor initializes the links at +0x24/+0x28 and the lock at +0x2C.
    Link link;
    GLock lock;

    GFxLoaderImpl(Param *) throw();
    // The SDK's GFxLoaderImpl::CreateMovie (GFxLoader::CreateMovie calls it).
    int FUN_00915070(const char *name, unsigned int flags);
    virtual GFxSharedState *GetSharedImpl() const;
    virtual ~GFxLoaderImpl() throw();
};
