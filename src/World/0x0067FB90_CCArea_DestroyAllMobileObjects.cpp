#include "CCArea.h"

// FUNCTION: 0x0067FB90
void CCArea::DestroyAllMobileObjects()
{
    while (!creatures.empty()) {
        DestroyMobileObject(*creatures.GetOrDefault(0));
    }
}
