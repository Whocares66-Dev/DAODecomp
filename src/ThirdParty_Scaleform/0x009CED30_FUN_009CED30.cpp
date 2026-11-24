#define GFXRESOURCEDATA_OUT_OF_LINE
#include "GFxResourceData/DataInterface.h"
// Invokes the first operation in the interface referenced by the key.
// FUNCTION: 0x009CED30
void GFxResourceData::DataInterface::AddRef(DataHandle key) {
    ((GRefCountBaseImpl*)key)->AddRef();
}
