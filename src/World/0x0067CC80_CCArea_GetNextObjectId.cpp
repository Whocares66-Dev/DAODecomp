#include "CCArea.h"

// FUNCTION: 0x0067CC80
int CCArea::GetNextObjectId(unsigned int* outId)
{
    ++objectCursor;
    if (objectCursor < (int)objectIds.size()) {
        *outId = objectIds[objectCursor];
        return 1;
    }
    return 0;
}
