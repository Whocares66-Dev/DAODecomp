// The original translation unit of CScriptLocation (0x007ABCB0..0x007ABEC0).

#include "PCH/ScriptingPCH.h"
#include "CScriptLocation.h"
#include "CResGFF.h"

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

// Exe quirk: only initializes area to OBJECT_INVALID (-1); position and
// orientation are intentionally left uninitialized.
// FUNCTION: 0x007ABD00
CScriptLocation::CScriptLocation()
{
    area = -1;
}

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
