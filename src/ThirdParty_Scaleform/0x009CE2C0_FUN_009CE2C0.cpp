#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
class GFxResourceDataValue {
public:
    GFxResourceData::DataInterface* unk0;
    void* unk4;
};
extern int DAT_00C1B7B0;

// Retains the resource key and writes its interface and key to the output.
// FUNCTION: 0x009CE2C0
void __fastcall FUN_009CE2C0(void* key, void*, GFxResourceDataValue* out)
{
    ((GFxResourceData::DataInterface*)&DAT_00C1B7B0)->FUN_009CED30(key);
    out->unk4 = key;
    out->unk0 = (GFxResourceData::DataInterface*)&DAT_00C1B7B0;
}

