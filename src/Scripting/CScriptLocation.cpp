// The original translation unit of CScriptLocation (0x007ABCB0..0x007ABEC0).

#include "PCH/ScriptingPCH.h"
#include "CScriptLocation.h"
#include "CResGFF.h"

// FUNCTION: 0x007ABCB0
int CScriptLocation::Equals(const CScriptLocation *other) const
{
    if (area == other->area)
    {
        if (Vector3::Equals(&orientation, &other->orientation))
        {
            if (Vector3::Equals(&position, &other->position))
            {
                return 1;
            }
        }
    }
    return 0;
}

// Vector3f zeroes the xyz components of position and orientation. The area starts at OBJECT_INVALID (-1).
// FUNCTION: 0x007ABD00
CScriptLocation::CScriptLocation()
{
    area = -1;
}

// FUNCTION: 0x007ABD20
unsigned int CScriptLocation::ReadFromGff(CResGFF *res, unsigned int *structId)
{
    int success;
    this->area = res->ReadFieldDWORD(structId, "Area", &success, 0);
    unsigned int ok = success & 1;
    this->orientation.x = res->ReadFieldFLOAT(structId, "OrientationX", &success, 0.0f);
    ok &= success;
    this->orientation.y = res->ReadFieldFLOAT(structId, "OrientationY", &success, 0.0f);
    ok &= success;
    this->orientation.z = res->ReadFieldFLOAT(structId, "OrientationZ", &success, 0.0f);
    ok &= success;
    this->position.x = res->ReadFieldFLOAT(structId, "PositionX", &success, 0.0f);
    ok &= success;
    this->position.y = res->ReadFieldFLOAT(structId, "PositionY", &success, 0.0f);
    ok &= success;
    this->position.z = res->ReadFieldFLOAT(structId, "PositionZ", &success, 0.0f);
    success &= ok;
    return success;
}

// FUNCTION: 0x007ABE10
unsigned int CScriptLocation::WriteToGff(CResGFF *g, unsigned int *gffStruct)
{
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
