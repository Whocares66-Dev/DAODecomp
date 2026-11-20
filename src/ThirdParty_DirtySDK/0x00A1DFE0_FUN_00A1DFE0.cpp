#include <string.h>
int DirtyMemGroupQuery();
namespace FESL { void* __cdecl Alloc(unsigned int size, unsigned int memtag, int group); }
// Forwards allocation of a zeroed DirtySDK object.
// FUNCTION: 0x00A1DFE0
void* FUN_00A1DFE0() {
    int group = DirtyMemGroupQuery();
    void* result = FESL::Alloc(0x3c, 0x70666c74, group);
    if (result == 0) return 0;
    memset(result, 0, 0x3c);
    *(int*)result = group;
    *((unsigned char*)result + 0x0c) = 0;
    return result;
}

