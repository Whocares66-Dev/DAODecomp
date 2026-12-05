// The original translation unit of the object 0x007ABCB0..0x007AC000 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CScriptLocation.h"
#include "CResGFF.h"
#include "GUI/GUITournamentScoreboard.h"
#include "GUI/TournamentScoreboardEntry.h"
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
#pragma hdrstop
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

// From src/Scripting/0x007ABCB0_CScriptLocation_Equals.cpp
// FUNCTION: 0x007ABCB0
int CScriptLocation::Equals(const CScriptLocation *other) const
{
    if (area == other->area)
    {
        if (Vector3::Equals((const Vector3 *)&orientation, (const Vector3 *)&other->orientation))
        {
            if (Vector3::Equals((const Vector3 *)&position, (const Vector3 *)&other->position))
            {
                return 1;
            }
        }
    }
    return 0;
}

// From src/Scripting/0x007ABD00_CScriptLocation_CScriptLocation.cpp
// Exe quirk: only initializes area to OBJECT_INVALID (-1); position and
// orientation are intentionally left uninitialized.
// FUNCTION: 0x007ABD00
CScriptLocation::CScriptLocation()
{
    area = -1;
}

// From src/Scripting/0x007ABD20_CScriptLocation_ReadFromGff.cpp
// FUNCTION: 0x007ABD20
unsigned int CScriptLocation::ReadFromGff(void *gff, unsigned int structId)
{
    unsigned int success;
    CResGFF *res = (CResGFF *)gff;
    unsigned int handle = structId;
    this->area = res->ReadFieldDWORD((void *)handle, "Area", (int *)&success, 0);
    unsigned int ok = success & 1;
    this->orientation.x = res->ReadFieldFLOAT((unsigned int *)handle, "OrientationX", (int *)&success, 0.0f);
    ok &= success;
    this->orientation.y = res->ReadFieldFLOAT((unsigned int *)handle, "OrientationY", (int *)&success, 0.0f);
    ok &= success;
    this->orientation.z = res->ReadFieldFLOAT((unsigned int *)handle, "OrientationZ", (int *)&success, 0.0f);
    ok &= success;
    this->position.x = res->ReadFieldFLOAT((unsigned int *)handle, "PositionX", (int *)&success, 0.0f);
    ok &= success;
    this->position.y = res->ReadFieldFLOAT((unsigned int *)handle, "PositionY", (int *)&success, 0.0f);
    ok &= success;
    this->position.z = res->ReadFieldFLOAT((unsigned int *)handle, "PositionZ", (int *)&success, 0.0f);
    return (volatile unsigned int &)success & ok;
}

// From src/Scripting/0x007ABE10_CScriptLocation_WriteToGff.cpp
// FUNCTION: 0x007ABE10
unsigned int CScriptLocation::WriteToGff(void *gff, void *gffStruct)
{
    CResGFF *g = (CResGFF *)gff;
    int s = g->WriteFieldDWORD(gffStruct, area, "Area") & 1;
    s &= g->WriteFieldFLOAT(gffStruct, orientation.x, "OrientationX");
    s &= g->WriteFieldFLOAT(gffStruct, orientation.y, "OrientationY");
    s &= g->WriteFieldFLOAT(gffStruct, orientation.z, "OrientationZ");
    s &= g->WriteFieldFLOAT(gffStruct, position.x, "PositionX");
    s &= g->WriteFieldFLOAT(gffStruct, position.y, "PositionY");
    return g->WriteFieldFLOAT(gffStruct, position.z, "PositionZ") & s;
}

CScriptLocation::~CScriptLocation()
{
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
