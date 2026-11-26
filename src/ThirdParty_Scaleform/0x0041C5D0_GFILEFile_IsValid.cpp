#include "gfx/GFILEFile.h"

// Returns whether the underlying stdio file was opened (GFile vftable slot 2).
// FUNCTION: 0x0041C5D0
bool GFILEFile::IsValid()
{
    return Opened;
}
