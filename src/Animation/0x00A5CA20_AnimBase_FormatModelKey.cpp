// Candidate for 0x00A5CA20 AnimBase::FormatModelKey.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

#include "AnimBase.h"


// FUNCTION: 0x00A5CA20
void AnimBase::FormatModelKey(unsigned int value, ECBase::ECString* dest)
{
    ECBase::ECString::Format(dest, L"%u", value & 0x7fffffff);
}
