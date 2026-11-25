// Candidate for 0x00747B50 CAppearance::SetGender.

#include "CAppearance.h"


// FUNCTION: 0x00747B50
void CAppearance::SetGender(unsigned char g)
{
    if ((unsigned char)(g - 1) <= 2) {
        gender = g;
        return;
    }
    gender = 1;
}
