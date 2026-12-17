#pragma once
#include "ECBase/ECString.h"
#include "Math/Float3.h"

// Each stage occupies 0x50 bytes. ReadAreaFields (0x00682A70) fills the position,
// the orientation's Y axis, the tag and the stage resource name in this record.
class AreaEntry
{
  public:
    // The copy and fill loops at 0x0067A9E0, 0x0067BCA0 and 0x0067BD10 copy each vector
    // component through x87 before assigning the strings at +0x18 and +0x34.
    Math::Float3 position;     // +0x00
    Math::Float3 direction;    // +0x0C
    ECBase::ECString tag;      // +0x18
    ECBase::ECString resource; // +0x34
};
