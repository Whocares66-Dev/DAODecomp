#include <Fesl/TitleInfo.h>

namespace Fesl {

// Returns the Xb360MultiSessionsCheck flag at +0x82 (vftable 0x00AE3310, slot 19).
// FUNCTION: 0x00423E30
bool TitleInfo::GetXb360MultiSessionsCheck() const
{
    return xb360MultiSessionsCheck;
}

}
