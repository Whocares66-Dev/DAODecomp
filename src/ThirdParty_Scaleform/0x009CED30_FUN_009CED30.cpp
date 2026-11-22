#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
// Invokes the first operation in the interface referenced by the key.
// FUNCTION: 0x009CED30
void GFxResourceData::DataInterface::FUN_009CED30(void* key) {
    typedef void (__thiscall *Operation)(void*);
    Operation* operations = *(Operation**)((char*)key + 8);
    operations[0](key);
}
