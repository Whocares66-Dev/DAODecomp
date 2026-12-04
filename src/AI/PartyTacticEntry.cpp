// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "PartyTacticEntry.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "ECBase/ECString.h"
#include "Messages/MessageObserver.h"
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
#include "Gff4/BlockRef.h"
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
