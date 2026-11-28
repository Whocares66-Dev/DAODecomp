#include "CScriptLocation.h"

#include "CResGFF.h"
#include "GUI/GUITournamentScoreboard.h"
#include "GUI/TournamentScoreboardEntry.h"

// From src/Scripting/0x0064DD90_CScriptLocation_CScriptLocation_copy.cpp
// FUNCTION: 0x0064DD90
CScriptLocation &CScriptLocation::operator=(const CScriptLocation &src)
{
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    orientation.x = src.orientation.x;
    orientation.y = src.orientation.y;
    orientation.z = src.orientation.z;
    area = src.area;
    return *this;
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

// From src/Scripting/0x0072B690_GUI_GUITournamentScoreboard_ForScript_SetTournamentScoreboardEntry.cpp
// FUNCTION: 0x0072B690
void GUI::GUITournamentScoreboard::ForScript_SetTournamentScoreboardEntry(unsigned int index,
                                                                          const ECBase::ECString &name,
                                                                          bool winner, bool isPlayer)
{
    if (index < 0xf)
    {
        ECBase::ECDynArray<TournamentScoreboardEntry *> *entries = GUITournamentScoreboard_data.GetValueAddress();
        (*entries->GetOrDefault(index))->field58.Set(name);
        (*entries->GetOrDefault(index))->field80.Set(winner);
        (*entries->GetOrDefault(index))->field90.Set(isPlayer);
    }
}
