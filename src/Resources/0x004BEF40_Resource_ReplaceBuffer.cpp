// ResourceSource.h carries a partial Resource declaration for its map helpers.
// Keep that helper distinct from the full buffer layout implemented here.
#define Resource ResourceSourceResource
#include "ECResMan/ResourceSource.h"
#undef Resource
#undef Yield

namespace Multithreading {
void Yield();
}

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
};

ResMan* __cdecl Manager();

}

namespace ECMemory {
void __cdecl Free(void* p);
}

class Resource {
public:
    int UpdateLoadState();
    void ReadOnFirstUse();
    unsigned char ReplaceBuffer(unsigned int length, unsigned int fileSize, void* newBytes);
    char pad0[0x1c];
    ECResMan::ResourceSource* source;  // +0x1C
    void* bytes;                       // +0x20
    int unk24;                         // +0x24
    int unk28;                         // +0x28
    unsigned int fileSize;             // +0x2C
    unsigned int length;               // +0x30
    int state;                         // +0x34
    unsigned short unk38;              // +0x38
    unsigned char unk3A;               // +0x3A
    bool unk3B;                        // +0x3B
    bool borrowed;                     // +0x3C
    bool read;                         // +0x3D
};

// FUNCTION: 0x004BEF40
unsigned char Resource::ReplaceBuffer(unsigned int length, unsigned int fileSize, void* newBytes) {
    int st;
    unsigned char result = 0;
    st = UpdateLoadState();
    while (st == 1) {
        ECResMan::Manager()->Unlock();
        Multithreading::Yield();
        ECResMan::Manager()->Lock(0);
        st = UpdateLoadState();
    }
    if (source->Lock(false)) {
        if (unk38 == 0 && !borrowed) {
            result = 1;
            this->fileSize = fileSize;
            this->length = length;
            unk3A = 0;
            ECMemory::Free(bytes);
            bytes = newBytes;
            if (newBytes != 0) {
                unk3B = true;
                read = false;
                ReadOnFirstUse();
            } else {
                unk3B = false;
                state = 0;
            }
        }
        source->Unlock();
    }
    return result;
}
