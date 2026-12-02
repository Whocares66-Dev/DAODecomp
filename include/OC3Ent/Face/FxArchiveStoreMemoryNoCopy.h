#pragma once
#include "OC3Ent/Face/FxObject.h"
#include <string.h>
#include <new>
namespace OC3Ent
{
namespace Face
{
class FxArchiveStore : public FxUseAllocator
{
  public:
    virtual bool vfunction1() = 0;
    virtual unsigned char vfunction2() = 0;
    virtual void vf08();
    virtual void vf0C();
    virtual bool vfunction5(void *, unsigned int) = 0;
    virtual bool vf14(const void *, unsigned int) = 0;
    virtual void vf18();
    virtual void vf1C();
    virtual int vf20();
    virtual ~FxArchiveStore()
    {
    }
    virtual void FUN_00A1C480();
    virtual unsigned GetKind();
};
class FxArchiveStoreMemoryNoCopy : public FxArchiveStore
{
  public:
    virtual bool vfunction1();
    virtual unsigned char vfunction2();
    virtual bool vfunction5(void *, unsigned int);
    virtual bool vf14(const void *, unsigned int); // 0x00A1C470
    virtual ~FxArchiveStoreMemoryNoCopy()
    {
    }
    virtual void FUN_00A1C480();
    static FxArchiveStoreMemoryNoCopy *FUN_00A1C490(unsigned size, unsigned *data);
    FxArchiveStoreMemoryNoCopy(unsigned n, unsigned *p) : data(p), endPtr(p), capacity(0), flags(0)
    {
        if (n != 0 && (unsigned)p > 0)
            capacity = (unsigned *)n;
        else
        {
            data = 0;
            endPtr = 0;
        }
    }
    union {
        unsigned *data;
        unsigned int unk4;
        unsigned int end;
        unsigned int unk04;
    };
    union {
        unsigned *endPtr;
        int pad8;
    };
    union {
        unsigned *capacity;
        int unkC;
        int unk0C;
        void *buffer;
    };
    union {
        unsigned flags;
        unsigned int cursor;
    };
};
} // namespace Face
} // namespace OC3Ent
