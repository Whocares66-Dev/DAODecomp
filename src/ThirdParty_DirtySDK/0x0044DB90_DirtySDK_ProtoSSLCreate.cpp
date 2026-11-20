#include <string.h>

namespace DirtySDK {
int DirtyMemGroupQuery();
void* ProtoSSLCreate();
}

namespace FESL {
void* __cdecl Alloc(unsigned int size, unsigned int tag, int group);
}

// FUNCTION: 0x0044DB90
void* DirtySDK::ProtoSSLCreate() {
    int group = DirtySDK::DirtyMemGroupQuery();
    void* state = FESL::Alloc(0x128, 0x7073736c, group);
    if (!state) return 0;
    memset(state, 0, 0x128);
    *(int*)((char*)state + 8) = group;
    return state;
}
