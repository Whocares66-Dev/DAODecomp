#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static int __stdcall ParseJointType(void* typeName);
};

// FUNCTION: 0x00596CF0
int __stdcall GraphicsStructures::ParseJointType(void* typeName)
{
    ECBase::ECString* s = (ECBase::ECString*)typeName;
    if (s->EqualsNoCase(L"Cylindrical")) {
        return 0;
    }
    if (s->EqualsNoCase(L"6DOF")) {
        return 1;
    }
    if (s->EqualsNoCase(L"Distance")) {
        return 2;
    }
    if (s->EqualsNoCase(L"Fixed")) {
        return 3;
    }
    if (s->EqualsNoCase(L"PointInPlane")) {
        return 4;
    }
    if (s->EqualsNoCase(L"PointOnLine")) {
        return 5;
    }
    if (s->EqualsNoCase(L"Prismatic")) {
        return 6;
    }
    if (s->EqualsNoCase(L"Pulley")) {
        return 7;
    }
    if (s->EqualsNoCase(L"Revolute")) {
        return 8;
    }
    return s->EqualsNoCase(L"Spherical") ? 9 : -1;
}
