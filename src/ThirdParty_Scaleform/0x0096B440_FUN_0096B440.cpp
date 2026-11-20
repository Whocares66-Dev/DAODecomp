#include <string.h>
struct GMemory { static void* __stdcall Alloc(unsigned int size); static void* __stdcall Realloc(void* ptr, unsigned int newSize); };
__forceinline bool Policy(unsigned f) { return (f >> 1) & 1; }
template<class T> struct GArrayDataBase {
    T* data; unsigned size; unsigned capacity;
    void Resize(unsigned newSize);
    __forceinline void Init() { data = 0; size = 0; capacity = 0; }
    __forceinline void Reserve() {
        unsigned c = capacity;
        unsigned f = c >> 30;
        if (f == 0 || !Policy(f) || (c & 0x3fffffff) <= 15) {
            capacity = (c & 0xc000000f) | 0xf;
            if (data != 0) {
                data = (T*)GMemory::Realloc(data, 0x3c);
            } else {
                data = (T*)GMemory::Alloc(0x3c);
                memset(data, 0, 0x3c);
            }
        }
    }
};
struct Pool {
    char* cur; char* start; char* end; char* last;
    GArrayDataBase<char*> blocks;
    int unk1C;
    Pool* FUN_0096B440();
};
// Starts a pool with its first 0x200-byte block.
// FUNCTION: 0x0096B440
Pool* Pool::FUN_0096B440() {
    GArrayDataBase<char*>* a = &blocks;
    a->Init();
    unk1C = 0;
    char* p = (char*)GMemory::Alloc(0x204);
    a->Reserve();
    unsigned n = a->size + 1;
    a->Resize(n);
    a->data[n - 1] = p;
    end = p + 0x200;
    start = p;
    cur = p;
    last = p;
    if (p) *p = 0;
    return this;
}
