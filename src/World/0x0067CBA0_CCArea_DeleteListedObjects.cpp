#include "CCArea.h"

// FUNCTION: 0x0067CBA0
void CCArea::DeleteListedObjects()
{
    while (!staticObjectIds.empty()) {
        DeleteObjectById(*staticObjectIds.GetOrDefault(0));
    }
}
