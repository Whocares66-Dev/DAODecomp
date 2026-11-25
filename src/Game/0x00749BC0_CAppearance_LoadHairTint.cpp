class TintFile {
public:
    bool LoadFromGdaRow(void* out, unsigned int row, int tableId);
};

#include "CAppearance.h"


// FUNCTION: 0x00749BC0
bool CAppearance::LoadHairTint(void* dest)
{
    return ((TintFile*)this)->LoadFromGdaRow(dest, hairColor, 0x54);
}
