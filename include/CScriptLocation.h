#pragma once

#include "Math/Vector3f.h"

class CResGFF;

// position and orientation are 16-aligned, zeroed 3-vectors (Vector3f): the
// constructor 0x007ABD00 zeroes x, y, z of each and nothing at +0xC/+0x1C;
// ScriptCommand::GETLOCATION 0x0065B349 and GETEVENTLOCATION copy them with
// movaps.
class CScriptLocation
{
  public:
    Vector3f position;
    Vector3f orientation;
    int area;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    CScriptLocation &operator=(const CScriptLocation &src);
    inline __declspec(noinline) CScriptLocation(const CScriptLocation &src)
        : position(src.position), orientation(src.orientation), area(src.area)
    {
    }
    int Equals(const CScriptLocation *other) const;
    CScriptLocation();
    ~CScriptLocation(); // 0x005BDCF0 (Stub::NoOp)
    unsigned int ReadFromGff(CResGFF *gff, unsigned int *structId);
    unsigned int WriteToGff(CResGFF *gff, unsigned int *gffStruct);
};
