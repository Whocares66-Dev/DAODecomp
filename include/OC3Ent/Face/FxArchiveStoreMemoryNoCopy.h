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
    // The exe's table (0x00B57C7C) is _purecall in every slot but the destructor's.
    virtual bool vfunction1() = 0;
    virtual unsigned char vfunction2() = 0;
    virtual bool vf08() = 0;
    virtual bool vf0C() = 0;
    virtual bool vfunction5(void *, unsigned int) = 0;
    virtual bool vf14(const void *, unsigned int) = 0;
    virtual unsigned vf18() = 0;
    virtual void vf1C(unsigned) = 0;
    virtual int vf20() = 0;
    virtual ~FxArchiveStore()
    {
    }
    virtual void FUN_00A1C480() = 0;
    virtual unsigned GetKind() = 0;
};
class FxArchiveStoreMemoryNoCopy : public FxArchiveStore
{
  public:
    virtual bool vfunction1();
    virtual unsigned char vfunction2();
    virtual bool vfunction5(void *, unsigned int);
    virtual bool vf14(const void *, unsigned int); // 0x00A1C470
    virtual bool vf08();                           // slot 2: the exe's folded return false (0x005C5E80)
    virtual bool vf0C();                           // slot 3: the exe's folded return true (0x004137C0)
    virtual unsigned vf18();                       // slot 6: 0x0041F050
    virtual void vf1C(unsigned value);             // slot 7: 0x00423EE0
    virtual int vf20();                            // slot 8: 0x00A222A0
    virtual ~FxArchiveStoreMemoryNoCopy()
    {
    }
    virtual void FUN_00A1C480();
    virtual unsigned GetKind(); // slot 11: 0x008CFEE0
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
