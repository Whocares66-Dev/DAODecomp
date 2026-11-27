#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/Allocator.h"
#include "Fesl/Debug.h"
#include "DirtySDK/TagField.h"
#include <intrin.h>
#include <stdio.h>
#include <string.h>

extern unsigned char DAT_00ADFF52[];
extern Fesl::Allocator* DAT_00C1D9E0;
extern Fesl::Debug* DAT_00C1D9E8;

namespace DirtySDK
{
int Base64Decode(int length, const unsigned char* input, void* out);
}

namespace Fesl
{

__forceinline bool FeslUnknown_0041F960::HasChunks() const
{
    return first != 0 && first != last;
}

__forceinline unsigned FeslUnknown_0041F960::GetSize() const
{
    if (length == 0)
        return capacity;
    return length;
}

__forceinline bool FeslUnknown_0041F960::Chunk::RemoveFromChain(FeslUnknown_0041F960* owner, unsigned char* key)
{
    Chunk* node = this;
    do {
        unsigned char* field = reinterpret_cast<unsigned char*>(owner->first + 1);
        if (DirtySDK::TagFieldFind(field, key)) {
            DirtySDK::TagFieldDelete(field, key);
            return true;
        }
        node = node->next;
    } while (node);
    return false;
}

// FUNCTION: 0x0041F8D0
FeslUnknown_0041F960& FeslUnknown_0041F960::operator=(const FeslUnknown_0041F960& other)
{
    if (this != &other) {
        unk04 = other.unk04;
        unk08 = other.unk08;
        capacity = other.capacity;
        length = other.length;
        unk18 = other.unk18;
        unk1C = other.unk1C;
        status = other.status;
        unk24 = other.unk24;
        if (other.first) {
            data = other.data;
            first = const_cast<Chunk* volatile&>(other.first);
            last = other.last;
            chunkCount = other.chunkCount;
        } else {
            data = other.data;
            last = 0;
            first = 0;
            chunkCount = 1;
        }
        chunkCount = other.chunkCount;
        ownsChunks = false;
        unk28 = other.unk28;
        unk2C = other.unk2C;
    }
    return *this;
}

// FUNCTION: 0x0041F960
void FeslUnknown_0041F960::FUN_0041F960()
{
    Chunk* p = first;
    if (p) {
        if (ownsChunks == 1) {
            do {
                Chunk* next = p->next;
                if (!DAT_00C1D9E0)
                    printf("no FESL allocator defined\n");
                DAT_00C1D9E0->vf08_Free(p, 3);
                p = next;
            } while (p);
        }
        chunkCount = 0;
        data = 0;
        last = 0;
        first = 0;
        ownsChunks = 0;
    }
}

// FUNCTION: 0x0041FA20
void FeslUnknown_0041F960::FUN_0041FA20(size_t size)
{
    if (first) {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        Chunk* node = (Chunk*)DAT_00C1D9E0->vf07_Allocate(size + 12, 3);
        node->next = 0;
        node->size = size;
        node->used = 0;
        last->next = node;
        last = node;
        data = reinterpret_cast<char*>(node + 1);
        memset(node + 1, 0, size);
        capacity += size;
        ++chunkCount;
    }
}

// FUNCTION: 0x0041FB30
void FeslUnknown_0041F960::FUN_0041FB30()
{
    Chunk* node = first;
    if (node && node != last) {
        _ReadWriteBarrier();
        while (node) {
            _ReadWriteBarrier();
            Chunk* next = node->next;
            if (next == last) {
                if (ownsChunks)
                    Allocator::GetInstance()->vf08_Free(next, 3);
                last = node;
                node->next = 0;
                data = reinterpret_cast<char*>(last + 1);
                --chunkCount;
                return;
            }
            node = next;
        }
    }
}

// FUNCTION: 0x0041FB90
char* FeslUnknown_0041F960::FUN_0041FB90(char* destination, int unused)
{
    Chunk* chunk = first;
    unsigned offset = 0;
    while (chunk) {
        Chunk* next = chunk->next;
        memcpy(destination + offset, chunk + 1, chunk->used);
        offset += chunk->used;
        chunk = next;
    }
    return destination;
}

// FUNCTION: 0x0041FBE0
char* FeslUnknown_0041F960::FUN_0041FBE0(char* destination, unsigned size)
{
    unsigned n = GetSize();
    if (!destination || size < n)
        return 0;
    if (!HasChunks())
        return static_cast<char*>(memcpy(destination, data, n));
    return FUN_0041FB90(destination, size);
}

// FUNCTION: 0x0041FC40
unsigned char* FeslUnknown_0041F960::FUN_0041FC40(const char* key)
{
    unsigned char* name = reinterpret_cast<unsigned char*>(const_cast<char*>(key));
    unsigned char* result = 0;
    Chunk* node = first;
    if (!node) {
        result = DirtySDK::TagFieldFind(reinterpret_cast<unsigned char*>(data), name);
        if (result)
            return result;
    } else {
        do {
            Chunk* next = node->next;
            result = DirtySDK::TagFieldFind(reinterpret_cast<unsigned char*>(node + 1), name);
            if (result)
                return result;
            node = next;
        } while (node);
    }
    return 0;
}

// FUNCTION: 0x0041FC90
unsigned char FeslUnknown_0041F960::FUN_0041FC90(unsigned char* key)
{
    _ReadWriteBarrier();
    Chunk* node = first;
    return node && node->RemoveFromChain(this, key);
}

// FUNCTION: 0x0041FDE0
bool FeslUnknown_0041F960::FUN_0041FDE0(const char* key, unsigned char* out, int size)
{
    unsigned char* value = FUN_0041FC40(key);
    if (value) {
        DirtySDK::TagFieldGetString(value, out, size, DAT_00ADFF52);
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x0041FE20
void FeslUnknown_0041F960::FUN_0041FE20()
{
    if (first) {
        Chunk* n = first->next;
        while (n) {
            Chunk* nx = n->next;
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            DAT_00C1D9E0->vf08_Free(n, 3);
            n = nx;
        }
        capacity = first->size;
        first->next = 0;
        first->used = 0;
        last = first;
        chunkCount = 1;
        data = reinterpret_cast<char*>(first + 1);
    }
    if (data)
        *data = 0;
    length = 0;
    status = 0;
    unk28 = 4;
}

// FUNCTION: 0x004202F0
bool FeslUnknown_0041F960::FUN_004202F0(const char* key, void* out, int size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    unsigned n = ((unsigned)(size + 2) / 3) * 4 + 1;
    unsigned char* buf = static_cast<unsigned char*>(DAT_00C1D9E0->vf07_Allocate(n, 2));
    if (!buf) {
        DAT_00C1D9E8->Printf(0, "--- out of memory\n");
        return false;
    }
    unsigned char* field = FUN_0041FC40(key);
    if (field) {
        DirtySDK::TagFieldGetString(field, buf, n, DAT_00ADFF52);
        if (n & 1) {
            DirtySDK::Base64Decode(((size + 2) / 3) * 4, buf, out);
        } else {
            DirtySDK::Base64Decode(((size + 2) / 3) * 4, buf, out);
        }
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(buf, 2);
        return true;
    }
    *buf = 0;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(buf, 2);
    return false;
}

// FUNCTION: 0x00424630
__int64 FeslUnknown_0041F960::FUN_00424630(const char* key, __int64 fallback)
{
    __int64 result = fallback;
    int storage[16];
    unsigned char* value = FUN_0041FC40(key);
    if (value) {
        DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char*>(storage), 64, DAT_00ADFF52);
        sscanf(reinterpret_cast<const char*>(storage), "%I64d", &result);
    }
    return result;
}

} // namespace Fesl
