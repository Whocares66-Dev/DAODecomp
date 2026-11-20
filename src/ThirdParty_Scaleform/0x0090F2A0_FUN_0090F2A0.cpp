#include <windows.h>
#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct Data { unsigned length; unsigned capacity; volatile long refs; char text[1]; };
extern Data DAT_00C16D9C;
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
// Constructs a reference-counted copy of a string, or shares the empty string.
// FUNCTION: 0x0090F2A0
Object* Object::FUN_0090F2A0(const char* s) {
    if (!s) {
        data = &DAT_00C16D9C;
        InterlockedExchangeAdd(&DAT_00C16D9C.refs, 1);
    } else {
        unsigned n = strlen(s);
        data = (Data*)GMemory::Alloc(n + 16);
        memcpy(data->text, s, n);
        data->text[n] = 0;
        data->refs = 1;
        data->length = n;
        data->capacity = n;
    }
    return this;
}

