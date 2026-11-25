// Candidate for 0x00747EB0 CAppearance::SetHeadPartVariation.

#include "CAppearance.h"


// FUNCTION: 0x00747EB0
void CAppearance::SetHeadPartVariation(unsigned char part, unsigned char value)
{
    if (part < 6) {
        headPartVariation[part] = value;
    }
}
