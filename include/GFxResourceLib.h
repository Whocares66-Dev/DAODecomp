#pragma once
#include <intrin.h>
class GRefCountBaseImpl {
public:
    int unk4, unk8, unkC;
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int);
    virtual ~GRefCountBaseImpl() throw();
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
struct Table;
void __fastcall FUN_0090B3D0(Table** self);
void __fastcall FUN_0090C070(void* self);
struct GFxResourceWeakLib;
typedef void (__fastcall *WeakRelease)(GFxResourceWeakLib*, int);
struct GFxResourceWeakLib {
    int unk0, unk4;
    WeakRelease* unk8;
    GFxResourceWeakLib(int) throw();
    void* operator new(unsigned int, void* p) throw() {
        GFxResourceWeakLib* w = (GFxResourceWeakLib*)p;
        w->unk4 = 0x56471e89;
        w->unk8 = (WeakRelease*)0x9fe1234a;
        return p;
    }
};
struct ResourceTable {
    Table* table;
    ResourceTable& operator=(int value) { table = (Table*)value; return *this; }
    ~ResourceTable() throw() { FUN_0090B3D0(&table); }
};
class GFxResourceLib : public GRefCountBase<GFxResourceLib> {
public:
    GFxResourceWeakLib* unk10;
    ResourceTable unk14;
    GFxResourceLib() throw();
    virtual ~GFxResourceLib() throw();
};
namespace GMemory { void* __stdcall Alloc(unsigned int); }



