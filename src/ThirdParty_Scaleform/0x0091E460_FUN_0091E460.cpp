#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
class GFxImageFileResourceCreator : public GFxResourceData::DataInterface {
public:
    virtual bool vf0C(GFxResource**, GFxResource**, void*);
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
    ((GFxResourceData::DataInterface*)(void*)creator)->FUN_009CED30(key);
    out->key = key;
    out->interfacePtr = creator;
}
