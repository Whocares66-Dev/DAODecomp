// Candidate for 0x00747E70 CAppearance::GetHeadPartId.

#include "CAppearance.h"


// FUNCTION: 0x00747E70
unsigned short CAppearance::GetHeadPartId(unsigned char part)
{
    if (part < 6) {
        return headPartId[part];
    }
    return 0xffff;
}
