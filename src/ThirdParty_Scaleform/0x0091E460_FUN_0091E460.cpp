#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
class GFxImageFileResourceCreator : public GFxResourceData::DataInterface {
public:
    typedef GFxResourceData::DataHandle DataHandle;
    virtual bool CreateResource(DataHandle, GFxResourceBindData*, GFxLoadStates*) const;
    typedef GFxResourceData::DataHandle DataHandle;
};
struct GFxResourceDataValue {
    GFxResourceData::DataInterface* interfacePtr;
    void* key;
};
__forceinline GFxImageFileResourceCreator* GetCreator() {
    static GFxImageFileResourceCreator DAT_00C3FAF0;
    return &DAT_00C3FAF0;
}
// Initializes resource data with the shared image file creator and its key.
// FUNCTION: 0x0091E460
void FUN_0091E460(GFxResourceDataValue* out, void* key) {
    GFxImageFileResourceCreator* creator = GetCreator();
    ((GFxResourceData::DataInterface*)(void*)creator)->AddRef(key);
    out->key = key;
    out->interfacePtr = creator;
}
