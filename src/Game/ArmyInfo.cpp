#include "ArmyInfo.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include <string>
#include "Gff4/BlockRef.h"
#include "Stub.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include <vector>
#include "Gff4/Template.h"

template <> std::basic_string<wchar_t>::~basic_string();

struct SaveTemplate : Gff4::Template
{
    Gff4::Template *get()
    {
        return this;
    }
    SaveTemplate(unsigned int k) : Gff4::Template(k)
    {
    }
};

struct FieldArgument
{
    unsigned int value;
    FieldArgument(unsigned int v) : value(v)
    {
    }
    FieldArgument(const FieldArgument &o) : value(o.value)
    {
    }
};

__forceinline void AddFieldInline(SaveTemplate &local, unsigned int id, unsigned int v)
{
    Gff4::Template &t = *local.get();
    typedef void (Gff4::Template::*NativeAddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*CopyAddField)(unsigned int, FieldArgument);
    (t.*reinterpret_cast<CopyAddField>(static_cast<NativeAddField>(&Gff4::Template::AddField)))(id, FieldArgument(v));
}

// From src/Game/0x006FC580_ArmyInfo_ArmyInfo.cpp
// FUNCTION: 0x006FC580
ArmyInfo::~ArmyInfo()
{
}

// From src/Game/0x006FC680_ArmyInfo_WriteToSave.cpp
// FUNCTION: 0x006FC680
void ArmyInfo::WriteToSave(void *saveStruct)
{
    Gff4::BlockRef *blk = reinterpret_cast<Gff4::BlockRef *>(saveStruct);
    if (*(int *)saveStruct != 0)
    {
        saveStruct = (void *)(unsigned int)(unsigned short)armyId.Get();
        blk->SetUInt16(0x41cc, (unsigned short *)&saveStruct);
        saveStruct = (void *)(unsigned int)(unsigned short)state.Get();
        blk->SetUInt16(0x41cd, (unsigned short *)&saveStruct);
        saveStruct = (void *)health.Get();
        blk->SetInt32(0x41ce, &saveStruct);
        if (blk->HasField(0x41cf))
        {
            *(unsigned char *)&saveStruct = reinterpret_cast<Stub *>(&updated)->GetByte_0xC();
            blk->SetInt8(0x41cf, (char *)&saveStruct);
        }
    }
}

unsigned int Crc32Wide(const void *data, int length);

static __forceinline unsigned int RegisterArmyMember(SmartData::IAttribute *object, const ECBase::ECString &name,
                                                     SmartData::IAttribute *member)
{
    unsigned int key = Crc32Wide(name.c_str(), name.size());
    object->AddMember(key, member);
    object->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
    return key;
}

// FUNCTION: 0x006FCBD0
ArmyInfo::ArmyInfo(int armyId_, int actionSet_)
    : actionSet(actionSet_), armyId(armyId_), state(0), health(-1), updated(false), cooldownTime(0.0f),
      cooldownPercent(0.0f)
{
    actionSet_ = RegisterArmyMember(this, L"ArmyId", &armyId);
    RegisterArmyMember(this, L"State", &state);
    RegisterArmyMember(this, L"Health", &health);
    RegisterArmyMember(this, L"Updated", &updated);
    RegisterArmyMember(this, L"CooldownTime", &cooldownTime);
    RegisterArmyMember(this, L"CooldownPercent", &cooldownPercent);
}

// From src/Game/0x006FDE00_ArmyInfo_DefineSaveStruct.cpp
// FUNCTION: 0x006FDE00
void *ArmyInfo::DefineSaveStruct(void *a)
{
    SaveTemplate local(0x49415450);
    AddFieldInline(local, 0x41cc, 2);
    AddFieldInline(local, 0x41cd, 2);
    AddFieldInline(local, 0x41ce, 5);
    AddFieldInline(local, 0x41cf, 1);
    return (void *)((Gff4::RootedFile *)a)->AddTemplate(&local);
}
