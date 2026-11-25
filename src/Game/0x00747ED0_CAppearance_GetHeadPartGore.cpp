// Candidate for 0x00747ED0 CAppearance::GetHeadPartGore.

#include "CAppearance.h"


// FUNCTION: 0x00747ED0
float CAppearance::GetHeadPartGore(unsigned char part)
{
    if (part < 6) {
        return headPartGore[part];
    }
    return 0.0f;
}
