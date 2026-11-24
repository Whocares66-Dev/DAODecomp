#define GFXRESOURCEDATA_OUT_OF_LINE
#include "GFxResourceData/DataInterface.h"

// Invokes the second entry in the interface stored at offset 8.
// FUNCTION: 0x0095EB50
void GFxResourceData::DataInterface::Release(DataHandle value) {
    ((GRefCountBaseImpl*)value)->Release();
}
