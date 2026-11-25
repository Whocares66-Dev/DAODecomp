#include "CCArea.h"

// FUNCTION: 0x0067CC00
int CCArea::GetFirstObjectId(unsigned int* outId)
{
    objectCursor = 0;
    if (objectIds.size() == 0) {
        return 0;
    }
    *outId = *objectIds.GetOrDefault(0);
    return 1;
}
