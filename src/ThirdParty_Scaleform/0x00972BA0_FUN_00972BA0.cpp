#include <intrin.h>
struct Block { int pad0; Block* next; int pad8[0x9ec / 4 - 2]; Block* link; };
struct GMemory { static void* __stdcall Alloc(unsigned int size); };
struct Pool { Block* first; Block* current; unsigned count; Block* freeList; void* Get(); };
// FUNCTION: 0x00972BA0
void* Pool::Get() {
    Block* p = freeList;
    if (p) { freeList = p->next; return p; }
    if (count < 0x7f) {
        void* result = (char*)current + count * 0x14;
        ++count;
        return result;
    }
    p = (Block*)GMemory::Alloc(0x9f0);
    p->link = 0;
    if (current) {
        Block* old = current;
        old->link = p;
        current = p;
        _ReadWriteBarrier();
        count = 1;
        return p;
    }
    first = p;
    current = p;
    count = 1;
    return p;
}
