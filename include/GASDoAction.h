#pragma once

#include <new>

#include "GASExecuteTag.h"
#include "GASActionBuffer.h"

struct GASRefTarget;
struct GASRefVtbl
{
    void *slot0;
    void(__fastcall *release)(GASRefTarget *, int);
};
struct GASRefTarget
{
    int unk0, unk4;
    GASRefVtbl *vt;
};
struct ActionData;
struct GASRefHolder
{
    ActionData *p;
    GASRefHolder() : p(0)
    {
    }
    __forceinline ~GASRefHolder() throw()
    {
        if (p)
            ((GASRefTarget *)p)->vt->release((GASRefTarget *)p, 0);
    }
    operator ActionData *() const
    {
        return p;
    }
    ActionData *operator->() const
    {
        return p;
    }
};

struct ActionData
{
    char pad[0x10];
    char *text;
    unsigned size;
};

struct Loader;

class GASDoAction : public GASExecuteTag
{
  public:
    virtual void NoOp_4(void *);
    virtual void vf08(void *, int);
    virtual bool vf18();

    GASDoAction()
    {
    }
    void FUN_00937ED0(void *);
    static void __stdcall FUN_009380D0(Loader *, int *);
    GASRefHolder unk4;
};
