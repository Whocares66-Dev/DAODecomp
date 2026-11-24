#include "Resource.h"

// FUNCTION: 0x004E6550
bool __stdcall Resource::ReplaceBufferIfValid(Resource* resource, unsigned int a, unsigned int b, unsigned int c) {
    if (resource != 0) {
        return resource->ReplaceBuffer(a, b, (void*)c);
    }
    return false;
}
