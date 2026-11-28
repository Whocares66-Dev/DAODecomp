// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "PartyTacticEntry.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"          // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
#define HasMember(args)                                                                                                \
    HasMember(args);                                                                                                   \
    static const int hasMemberPureSpecifier
#define GetMemberId(args)                                                                                              \
    GetMemberId(args);                                                                                                 \
    static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Gff4/BlockRef.h"
#include "Stub.h"
#include <string.h>
#include <vector>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"

namespace
{
// An expression temporary avoids VC8 treating a named string as a GS buffer.
// Inline the derived constructor so SetValue uses the temporary address rather
// than the base constructor return value, as in the original call sequence.
struct EmptyString : ECBase::ECString
{
    __forceinline EmptyString() : ECBase::ECString(L"")
    {
    }
};
} // namespace

__forceinline void AddSaveField(Gff4::Template &local, unsigned int id, unsigned int value)
{
    local.AddField(id, Gff4::FieldType(value));
}

// From src/AI/0x007ABEC0_PartyTacticEntry_Reset.cpp
// FUNCTION: 0x007ABEC0
void PartyTacticEntry::Reset()
{
    enabled.Set(true);
    target.Set(0);
    condition.Set(0);
    command.Set(0);
    commandParam.Set(0);
    commandItem.Set(-1);
    itemName.Set(EmptyString());
    itemIcon.Set(EmptyString());
    itemResRef.Assign(L"");
    itemTag.Assign(L"");
}

// From src/AI/0x007ACCA0_PartyTacticEntry_PartyTacticEntry.cpp
// FUNCTION: 0x007ACCA0
PartyTacticEntry::~PartyTacticEntry()
{
}

// From src/AI/0x007AD310_PartyTacticEntry_PartyTacticEntry.cpp
// FUNCTION: 0x007AD310
PartyTacticEntry::PartyTacticEntry()
    : SmartData::SmartObject(), enabled(false), target(0), targetId(0u), condition(0), conditionId(0u), command(0),
      commandParam(0), commandItem(0xffffffffu), itemName(ECBase::ECString()), itemIcon(ECBase::ECString())
{
    AddNamedMember(L"Enabled", &enabled);
    AddNamedMember(L"Target", &target);
    AddNamedMember(L"TargetID", &targetId);
    AddNamedMember(L"Condition", &condition);
    AddNamedMember(L"ConditionID", &conditionId);
    AddNamedMember(L"Command", &command);
    AddNamedMember(L"CommandParam", &commandParam);
    AddNamedMember(L"CommandItem", &commandItem);
    AddNamedMember(L"ItemName", &itemName);
    AddNamedMember(L"ItemIcon", &itemIcon);
    enabled.Set(true);
}

// From src/AI/0x007AD880_PartyTacticEntry_WriteToSave.cpp
// FUNCTION: 0x007AD880
void PartyTacticEntry::WriteToSave(void *saveStruct)
{
    Gff4::BlockRef *blk = (Gff4::BlockRef *)saveStruct;
    if (*(int *)saveStruct == 0)
        return;
    *(unsigned char *)&saveStruct = ((Stub *)&enabled)->GetByte_0xC();
    blk->SetUInt8(0x41b9, &saveStruct);
    *(unsigned char *)&saveStruct = (unsigned char)target.Get();
    blk->SetUInt8(0x41ba, &saveStruct);
    saveStruct = (void *)(unsigned short)condition.Get();
    blk->SetUInt16(0x41bb, (unsigned short *)&saveStruct);
    saveStruct = (void *)command.Get();
    blk->SetInt32(0x41bc, &saveStruct);
    saveStruct = (void *)commandParam.Get();
    blk->SetInt32(0x41bd, &saveStruct);
    if (blk->HasField(0x41c5))
    {
        blk->SetStringById(0x41c5, &itemTag);
        blk->SetStringById(0x41c6, &itemResRef);
    }
    saveStruct = (void *)targetId.Get();
    blk->SetUInt32(0x41b2, &saveStruct);
    saveStruct = (void *)conditionId.Get();
    blk->SetUInt32(0x41b3, &saveStruct);
}

// From src/AI/0x007AF190_PartyTacticEntry_DefineSaveStruct.cpp
// FUNCTION: 0x007AF190
unsigned int PartyTacticEntry::DefineSaveStruct(Gff4::RootedFile *file)
{
    Gff4::Template local(0x31455450);
    AddSaveField(local, 0x41b9, 0);
    AddSaveField(local, 0x41ba, 0);
    AddSaveField(local, 0x41bb, 2);
    AddSaveField(local, 0x41bc, 5);
    AddSaveField(local, 0x41bd, 5);
    AddSaveField(local, 0x41c5, 0xe);
    AddSaveField(local, 0x41c6, 0xe);
    AddSaveField(local, 0x41b2, 4);
    AddSaveField(local, 0x41b3, 4);
    return file->AddTemplate(&local);
}
