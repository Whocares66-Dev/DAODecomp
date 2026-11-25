#include "CCCreature.h"
#include "CAppearance.h"

// FUNCTION: 0x006A3650
unsigned char CCCreature::GetGender()
{
    return appearance->gender;
}