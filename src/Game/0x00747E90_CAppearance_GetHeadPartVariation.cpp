// Candidate for 0x00747E90 CAppearance::GetHeadPartVariation.

#include "CAppearance.h"


// FUNCTION: 0x00747E90
unsigned char CAppearance::GetHeadPartVariation(unsigned char part)
{
    if (part < 6) {
        return headPartVariation[part];
    }
    return 0xff;
}
