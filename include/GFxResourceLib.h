#pragma once
#include "GRefCountBase.h"
#include "dao_vc8_intrin.h"
#include <new>
struct Table;
void __fastcall FUN_0090B3D0(Table** self);
void __fastcall FUN_0090C070(void* self);
struct GFxResourceWeakLib;
typedef void (__fastcall *WeakRelease)(GFxResourceWeakLib*, int);
struct GFxResourceWeakLib {
    int unk0, unk4;
    WeakRelease* unk8;
    GFxResourceWeakLib(int) throw();
};
struct ResourceTable {
    Table* table;
    ResourceTable& operator=(int value) { table = (Table*)value; return *this; }
    ~ResourceTable() throw() { FUN_0090B3D0(&table); }
};
class GFxResourceLib : public GRefCountBase<GFxResourceLib> {
public:
    class ResourceSlot;
    GFxResourceWeakLib* unk10;
    ResourceTable unk14;
    GFxResourceLib() throw();
    virtual ~GFxResourceLib() throw();
};
namespace GMemory { void* __stdcall Alloc(unsigned int); }



