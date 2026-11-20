#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct Data { unsigned length; unsigned capacity; volatile long refs; char text[1]; };
struct Object {
    Data* data;
    char pad[0xec];
    Object* unkF0;
    Object* FUN_0090F2A0(const char*);
    void FUN_009252F0(Object*);
    void FUN_00926AA0(const char*);
};
// Constructs a string and passes it to the object at offset 0xF0.
// FUNCTION: 0x00926AA0
void Object::FUN_00926AA0(const char* s) {
    if (unkF0) {
        Object* p = (Object*)&s;
        p->FUN_0090F2A0(s);
        unkF0->FUN_009252F0(p);
        Data* data = *(Data**)&s;
        if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
            GMemory::Free(data);
    }
}

