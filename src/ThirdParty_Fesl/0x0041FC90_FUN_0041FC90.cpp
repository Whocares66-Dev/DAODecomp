#include <intrin.h>

namespace DirtySDK {
    unsigned char* TagFieldFind(unsigned char* record, unsigned char* key);
    int TagFieldDelete(unsigned char* record, unsigned char* key);
}

struct TagFieldOwner;

struct Chunk {
    unsigned size;
    unsigned used;
    Chunk* next;
    unsigned char data[1];
    __forceinline bool RemoveFromChain(TagFieldOwner* owner, unsigned char* key);
};

struct TagFieldOwner {
    int pad0[12];
    Chunk* head;
    unsigned char FUN_0041FC90(unsigned char* key);
};

__forceinline bool Chunk::RemoveFromChain(TagFieldOwner* owner, unsigned char* key)
{
    Chunk* node = this;
    do {
        unsigned char* field = owner->head->data;
        if (DirtySDK::TagFieldFind(field, key)) {
            DirtySDK::TagFieldDelete(field, key);
            return true;
        }
        node = node->next;
    } while (node);
    return false;
}

// Searches the head chunk for the key on each iteration and deletes the first field found.
// FUNCTION: 0x0041FC90
unsigned char TagFieldOwner::FUN_0041FC90(unsigned char* key)
{
    _ReadWriteBarrier();
    Chunk* first = head;
    return first && first->RemoveFromChain(this, key);
}
