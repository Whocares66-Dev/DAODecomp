// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/UserInfoRecord.h"

namespace Fesl
{
// FUNCTION: 0x0041CC90
UserInfoRecord::UserInfoRecord()
{
    userId = 0;
    name[0] = 0;
    nameSpace[0] = 0;
    xuid = 0;
    masterUserId = 0;
}
} // namespace Fesl
