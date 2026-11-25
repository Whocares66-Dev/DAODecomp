#include "CCArea.h"


#include "CCObject.h"

// FUNCTION: 0x00695150
unsigned char CCObject::IsInChunkedArea()
{
    CCArea* area = GetArea();
    if (area != 0) {
        return area->IsChunkedLayout();
    }
    return 0;
}
