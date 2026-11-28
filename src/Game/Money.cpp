#include "Money.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "DirtyFlaggable.h"
#include "DirtyFlaggableInline.h"
#include "Gff4/TypeWord.h" // verified class header (tools/adopt.py)
#include "Gff4/Template.h" // verified class header (tools/adopt.py)

typedef void(__thiscall *AttrSetFn)(void *self, int value);

template <> void Core::VectorBase::VectorRemoveValue<void *>(void **value) throw();

inline DirtyFlaggable::~DirtyFlaggable()
{
    s_registry.VectorRemoveValue<void *>(const_cast<void **>(&((void *const &)this)));
}

// From src/Game/0x007C9F50_Money_UpdateDenominations.cpp
// FUNCTION: 0x007C9F50
void Money::UpdateDenominations()
{
    void **vg = *(void ***)&gold;
    int t = total.Get();
    ((AttrSetFn)vg[21])(&gold, t / 10000);
    void **vs = *(void ***)&silver;
    ((AttrSetFn)vs[21])(&silver, (total.Get() % 10000) / 100);
    void **vc = *(void ***)&copper;
    ((AttrSetFn)vc[21])(&copper, total.Get() % 100);
}

// From src/Game/0x007C9FE0_Money_Add.cpp
// FUNCTION: 0x007C9FE0
void Money::Add(int amount)
{
    total.Set(total.Get() + amount);
    UpdateDenominations();
    dirty = 1;
}

// From src/Game/0x007CA020_Money_Subtract.cpp
// FUNCTION: 0x007CA020
void Money::Subtract(int amount)
{
    void **vt = *(void ***)&total;
    int g = total.Get();
    ((AttrSetFn)vt[21])(&total, g - amount);
    UpdateDenominations();
    dirty = 1;
}

// From src/Game/0x007CA060_Money_Save.cpp
// FUNCTION: 0x007CA060
void Money::Save(void *blockRef)
{
    if (*(int *)blockRef != 0)
    {
        Gff4::BlockRef *obj = (Gff4::BlockRef *)blockRef;
        blockRef = (void *)((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                  SmartData::ObserverNotification> *)((char *)this + 0x90))
                       ->Get();
        obj->SetInt32(0x3f54, &blockRef);
    }
}

// From src/Game/0x007CA090_Money_SaveEmpty.cpp
// FUNCTION: 0x007CA090
void Money::SaveEmpty(void *blockRef)
{
    if (*(int *)blockRef != 0)
    {
        int value = 0;
        ((Gff4::BlockRef *)blockRef)->SetInt32(0x3f54, &value);
    }
}

// From src/Game/0x007CA0C0_Money_Load.cpp
// FUNCTION: 0x007CA0C0
void Money::Load(void *blockRef)
{
    if (*(int *)blockRef != 0)
    {
        int v = total.Get();
        void **vt = *(void ***)&total;
        unsigned int r = ((Gff4::BlockRef *)blockRef)->GetRawDword(0x3f54, (unsigned int *)&v);
        ((AttrSetFn)vt[21])(&total, (int)r);
        UpdateDenominations();
    }
}

// From src/Game/0x007CA110_Money_Money.cpp
// FUNCTION: 0x007CA110
Money::~Money()
{
}

// From src/Game/0x007CA4B0_Money_SaveSchema.cpp
// FUNCTION: 0x007CA4B0
void Money::SaveSchema(void *saveTemplate)
{
    Gff4::Template *t = static_cast<Gff4::Template *>(saveTemplate);
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWord)(unsigned int, Gff4::TypeWord);
    (t->*reinterpret_cast<AddTypeWord>(static_cast<AddField>(&Gff4::Template::AddField)))(0x3f54, 5);
}

// From src/Game/0x007CA240_Money_Money.cpp
// The original hashes each member name through a reference to the caller's
// temporary: an inline helper called with a literal (a named local would get a
// /GS buffer cookie).
static __forceinline void RegisterNamedMember(Money *self, const ECBase::ECString &name, void *attr)
{
    unsigned int h = Crc32Wide((void *)name.c_str(), name.size());
    SmartData::IAttribute *a = self;
    a->AddMember(h, attr);
    a->SetMemberName((ECBase::ECString *)&name, h);
}

// FUNCTION: 0x007CA240
Money::Money(int arg1) : gold(0), silver(0), copper(0), total(0)
{
    ownerId = arg1;
    ownerId = ownerId;
    RegisterNamedMember(this, L"Gold", &gold);
    RegisterNamedMember(this, L"Silver", &silver);
    RegisterNamedMember(this, L"Copper", &copper);
    RegisterNamedMember(this, L"Total", &total);
}
