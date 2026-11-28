#pragma once
#include "GRefCountBase.h"
#include <new>

struct Interface;
struct Value
{
    unsigned char type, unk1;
    unsigned short unk2;
    int unk4, unk8, unkC;

    void FUN_00983360() throw();
    void FUN_00984280(Interface *) throw();
    void FUN_00984200(Interface *) throw();
    void FUN_00983EA0(Interface *) throw();
    Value *FUN_00982B90(Interface *) throw();
    void FUN_00983480(const Value *) throw();
    __forceinline void Clear() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
};
struct Entry
{
    int pad[4];
    void FUN_0099E960();
};
struct Object
{
    int pad[2];
    void **vtable;
};
struct Container
{
    int unk0;
    Object *p;
    int unk8;
    void FUN_00924F90();
};
class GASLocalFrame : public GRefCountBase<GASLocalFrame>
{
  public:
    Container container;
    Entry entry;
    int a[4], b[4];
    GASLocalFrame() throw()
    {
        for (int i = 0; i < 7; i++)
            ((int *)&container)[i] = 0;
        *(char *)a = 0;
        *(char *)b = 0;
    }
    virtual ~GASLocalFrame() throw();
    static GASLocalFrame *__fastcall FUN_00939360(char *p);
};
