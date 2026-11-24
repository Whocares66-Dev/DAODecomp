// ResourceSource.h reserves the block metadata in Resource::pad1C.
// Supply the separately compiled Resource member declaration for this TU.
#include "ECResMan/ResourceSource.h"

namespace stdext {
template<> Resource*& hash_map<ECBase::ECString*, Resource*>::operator[](ECBase::ECString* const&);
template<> unsigned int hash_map<ECBase::ECString*, Resource*>::erase(ECBase::ECString* const&);
}

namespace ECResMan {
struct RIMSource : ResourceSource {
    int pad1[(0xe8 - sizeof(ResourceSource)) / 4];
    int unkE8;
    int unkEC;
    char* unkF0;
    int pad2[(0x100 - 0xf4) / 4];
    int unk100;
    bool AttachBlock();
};
}

// FUNCTION: 0x004CE8E0
bool ECResMan::RIMSource::AttachBlock()
{
    ResourceMap::Base& blocks = map;
    unsigned int count = blocks.size();
    if (!Lock(false)) {
        return true;
    }
    if (count > 0) {
        int offset = 0;
        do {
            ECBase::ECString* key = reinterpret_cast<ECBase::ECString*>(unkF0 + offset);
            Resource* block = blocks[key];
            if (block != 0) {
                block->AttachMemory((void*)((unkE8 - unk100) + *(int*)((char*)block + 0x28)), *(unsigned int*)((char*)block + 0x30));
            } else {
                key = reinterpret_cast<ECBase::ECString*>(unkF0 + offset);
                blocks.erase(key);
            }
            offset += sizeof(ECBase::ECString);
            count = count - 1;
        } while (count != 0);
    }
    Unlock();
    return true;
}
