#pragma once
#include "GRefCountBase.h"

class GFxTask : public GRefCountBase<GFxTask>
{
  public:
    volatile int unk10;
    volatile int unk14;
    __forceinline GFxTask(int value) throw() : unk10(value), unk14(0)
    {
        SetRefCountMode(1);
    }
    virtual ~GFxTask() throw()
    {
    }
    virtual void vfunction2_for_GFxLoaderTask() = 0;
    virtual void vf08(char)
    {
    }
};

class GFxLoaderTask;
struct UnkOwner;
struct UnkVTable
{
    void(__thiscall *addref)(UnkOwner *);
    void(__fastcall *release)(UnkOwner *, int);
};
struct UnkOwner
{
    int unk0[2];
    UnkVTable *vtable;
    int unkC[12];
    struct
    {
        void FUN_00913590(GFxLoaderTask *);
    } *unk3C;
};

struct GFxLoadStates;

// Keep this retaining pointer separate from other partial GPtr declarations.
namespace GFxLoaderTaskDetail
{
template <class T> struct GPtr
{
    T *p;
    __forceinline GPtr(UnkOwner *x) throw()
    {
        if (x)
            x->vtable->addref(x);
        p = reinterpret_cast<T *>(x);
    }
    __forceinline T *operator->() const
    {
        return p;
    }
    __forceinline operator T *() const
    {
        return p;
    }
    __forceinline T *Get() const
    {
        return p;
    }
};

} // namespace GFxLoaderTaskDetail

class GFxLoaderTask : public GFxTask
{
  public:
    GFxLoaderTaskDetail::GPtr<GFxLoadStates> loadStates;
    GFxLoaderTask(UnkOwner *, int) throw();
    virtual ~GFxLoaderTask() throw();
    void FUN_0091D370(void *, int);
};
