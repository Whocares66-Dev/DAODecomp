#include <string.h>
#pragma function(memcmp)
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
} }
struct FxStringData { char* data; unsigned int capacity; unsigned int size; };
// Compares the contents of two lazily allocated strings.
// FUNCTION: 0x00A08D30
bool __cdecl FUN_00A08D30(FxStringData* a, FxStringData* b) {
    unsigned int count = a->size;
    if (count == b->size) {
        if (!b->data) {
            char* p = (char*)OC3Ent::Face::FxAlloc(16);
            char* old = b->data;
            b->data = p;
            unsigned int capacity = b->capacity;
            b->capacity = 16;
            (volatile unsigned&)b->size = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        b->data[b->size] = 0;
        char* data = b->data;
        if (!a->data) {
            char* p = (char*)OC3Ent::Face::FxAlloc(16);
            char* old = a->data;
            a->data = p;
            unsigned int capacity = a->capacity;
            a->capacity = 16;
            (volatile unsigned&)a->size = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        a->data[a->size] = 0;
        return !memcmp(a->data, data, (volatile unsigned&)count);
    }
    return false;
}

