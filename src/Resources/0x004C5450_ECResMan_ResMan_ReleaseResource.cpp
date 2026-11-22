// Supplement the shared declaration with the separately compiled operation.
// The typedef adds no storage; pad1C retains its layout.
#define pad1C typedef ResourcePaddingByte; void DropReference(); char pad1C
#include "ECResMan/ResourceSource.h"
#undef pad1C

namespace ECResMan {
class ResMan {
public:
    static void __stdcall ReleaseResource(void* resource);
};
}



// FUNCTION: 0x004C5450
void __stdcall ECResMan::ResMan::ReleaseResource(void* resource) {
    Resource* r = (Resource*)resource;
    if (r) {
        ECResMan::ResourceSource* src = *(ECResMan::ResourceSource**)((char*)r + 0x1c);
        if (src && src->Lock(false)) {
            r->DropReference();
            src->Unlock();
        }
    }
}



