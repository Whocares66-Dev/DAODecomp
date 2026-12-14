#include "PCH/GamePCH.h"
#include "Money.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "DirtyFlaggable.h"
#include "ECBase/ECDynArray.h"
#include "DirtyFlaggableInline.h"
#include "Gff4/Template.h"
#include "Gff4/FieldTypeCode.h"

// FUNCTION: 0x007C9F50
void Money::UpdateDenominations()
{
    gold.Set(total.Get() / 10000);
    silver.Set((total.Get() % 10000) / 100);
    copper.Set(total.Get() % 100);
}

// FUNCTION: 0x007C9FE0
void Money::Add(int amount)
{
    total.Set(total.Get() + amount);
    UpdateDenominations();
    dirty = 1;
}

// FUNCTION: 0x007CA020
void Money::Subtract(int amount)
{
    total.Set(total.Get() - amount);
    UpdateDenominations();
    dirty = 1;
}

// FUNCTION: 0x007CA060
void Money::Save(Gff4::BlockRef *blockRef)
{
    if (blockRef->block != 0)
    {
        int value = total.Get();
        blockRef->SetInt32(Gff4::FieldId::SavegameMoney, value);
    }
}

// FUNCTION: 0x007CA090
void Money::SaveEmpty(Gff4::BlockRef *blockRef)
{
    if (blockRef->block != 0)
    {
        int value = 0;
        blockRef->SetInt32(Gff4::FieldId::SavegameMoney, value);
    }
}

// FUNCTION: 0x007CA0C0
void Money::Load(Gff4::BlockRef *blockRef)
{
    if (blockRef->block != 0)
    {
        unsigned int v = total.Get();
        total.Set(blockRef->GetRawDword(Gff4::FieldId::SavegameMoney, v));
        UpdateDenominations();
    }
}

// FUNCTION: 0x007CA110
Money::~Money()
{
}

// FUNCTION: 0x007CA240
Money::Money(int owner) : gold(0), silver(0), copper(0), total(0)
{
    ownerId = owner;
    RegisterNamedMember(this, L"Gold", &gold);
    RegisterNamedMember(this, L"Silver", &silver);
    RegisterNamedMember(this, L"Copper", &copper);
    RegisterNamedMember(this, L"Total", &total);
}

// FUNCTION: 0x007CA4B0
void Money::SaveSchema(Gff4::Template *t, Gff4::RootedFile *registry)
{
    t->AddField(Gff4::FieldId::SavegameMoney, Gff4::kFieldTypeSint32);
}
