#pragma once
#include "ECBase/ECString.h"
#include "Math/Vector3.h"

// Each stage occupies 0x50 bytes. ReadAreaFields (0x00682A70) fills the position,
// the orientation's Y axis, the tag and the stage resource name in this record.
class AreaEntry
{
  public:
    Vector3 position;          // +0x00
    Vector3 direction;         // +0x0C
    ECBase::ECString tag;      // +0x18
    ECBase::ECString resource; // +0x34

    // The copy and fill loops at 0x0067A9E0, 0x0067BCA0 and 0x0067BD10 copy each vector
    // component through x87 before assigning the strings at +0x18 and +0x34.
    AreaEntry &operator=(const AreaEntry &other)
    {
        CopyVector(position, other.position);
        CopyVector(direction, other.direction);
        tag = other.tag;
        resource = other.resource;
        return *this;
    }

  private:
    static void CopyVector(Vector3 &dest, const Vector3 &source)
    {
        dest.x = source.x;
        dest.y = source.y;
        dest.z = source.z;
    }
};
