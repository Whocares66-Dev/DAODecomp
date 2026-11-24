#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
extern int DAT_00C1B7B0;

// Retains the resource key and writes its interface and key to the output.
// FUNCTION: 0x009CE2C0
void __fastcall FUN_009CE2C0(void* key, void*, GFxResourceData* out)
{
    out->GFxResourceData::GFxResourceData((GFxResourceData::DataInterface*)&DAT_00C1B7B0, key);
}
