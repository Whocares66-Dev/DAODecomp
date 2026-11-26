#include "ItemMove.h"
#include "CDataArrays.h"
#include <intrin.h>

class Money {
public:
    void Subtract(int amount);
};

class Item;

// Inventory's polymorphic holder interface (the ItemLocation header only
// exposes its static move helper).
class InventoryItemLocation {
public:
    virtual ~InventoryItemLocation();
    virtual void Add();
    virtual ItemMove Remove(Item* item, int count);
};

namespace SmartData {
template<class T>
class Attribute {
public:
    __declspec(noinline) const T& Get() const { return *(T*)((char*)this + 0xc); }
    int pad[4];
};
}

class Item {
public:
    char pad0[0x2c4];
    unsigned char isPlot;
    char pad2c5[0x19f];
    unsigned short type;
    inline unsigned short GetType() const { return type; }
};

class Inventory {
public:
    int pad0[2];
    SmartData::Attribute<InventoryItemLocation*> backpack;
    SmartData::Attribute<InventoryItemLocation*> plotItems;
    SmartData::Attribute<Money*> money;
    ItemMove Remove(Item* item, int count);
};

class CommandObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

class Commands {
public:
    int ExamineStart(void* command, void* object);
};

class EffectMatcher {
public:
    int pad0[21];
    CDataArrays arrays;
    static bool __stdcall VfxIs(void* effect, int value);
};

class DeathblowParams {
public:
    DeathblowParams();
    int unk0;
    unsigned char unk4;
    char pad5[3];
    int unk8;
    int unkC;
    unsigned char unk10;
    char pad11[3];
    float unk14;
    float unk18;
    int unk1C;
    float unk20;
    float unk24;
    float unk28;
    char pad2C[4];
    unsigned char unk30;
    unsigned char unk31;
    char pad32[2];
    int unk34;
    float unk38;
};

namespace Gff4 {
class BlockRef {
public:
    void GetReferenceField(void* out, int fieldId);
    void SetReferenceNull();
    void GetStructListField(void* out, unsigned int id);
    void ResizeList(int count);
};
}

class CurrentActionQueue {
public:
    static void WriteBlank(void* structRef);
};

// From src/Game/0x00740300_Inventory_Remove.cpp
// FUNCTION: 0x00740300
ItemMove Inventory::Remove(Item* item, int count)
{
    ItemMove result;
    if (item != 0) {
        if (item->isPlot != 0) {
            result = plotItems.Get()->Remove(item, count);
        }
        else if (item->GetType() == 0x11) {
            money.Get()->Subtract(count);
            result.item = reinterpret_cast<CCItem*>(item);
            result.success = 1;
            result.itemChanged = 1;
        }
        else {
            result = backpack.Get()->Remove(item, count);
        }
    }
    return result;
}

// From src/Game/0x007421E0_Commands_ExamineStart.cpp
// FUNCTION: 0x007421E0
int Commands::ExamineStart(void* command, void* object)
{
    ((CommandObject*)object)->Slot4();
    return 1;
}

// From src/Game/0x00742D10_EffectMatcher_VfxIs.cpp
// FUNCTION: 0x00742D10
bool __stdcall EffectMatcher::VfxIs(void* effect, int value)
{
    EffectMatcher* self = (EffectMatcher*)effect;
    return self->arrays.GetInteger(2) == value;
}

// From src/Game/0x00742D60_DeathblowParams_DeathblowParams.cpp
// FUNCTION: 0x00742D60
DeathblowParams::DeathblowParams()
{
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk0 = -1;
    unk4 = 0;
    _ReadWriteBarrier();
    unk8 = 0;
    _ReadWriteBarrier();
    unkC = 0;
    _ReadWriteBarrier();
    unk10 = 0;
    _ReadWriteBarrier();
    unk20 = 0.0f;
    _ReadWriteBarrier();
    unk24 = 0.0f;
    _ReadWriteBarrier();
    unk28 = 0.0f;
    _ReadWriteBarrier();
    unk30 = 0;
    _ReadWriteBarrier();
    unk38 = 0.0f;
    _ReadWriteBarrier();
    unk31 = 0;
    _ReadWriteBarrier();
    unk34 = 0;
}

// From src/Game/0x00743D80_CurrentActionQueue_WriteBlank.cpp
// FUNCTION: 0x00743D80
void CurrentActionQueue::WriteBlank(void* structRef)
{
    int local_18[3];
    int local_c[3];
    Gff4::BlockRef* ref = (Gff4::BlockRef*)structRef;
    ref->GetReferenceField(local_c, 0x4150);
    ((Gff4::BlockRef*)local_c)->SetReferenceNull();
    ref->GetStructListField(local_18, 0x415a);
    if (local_18[0] != 0) {
        ((Gff4::BlockRef*)local_18)->ResizeList(0);
    }
}
