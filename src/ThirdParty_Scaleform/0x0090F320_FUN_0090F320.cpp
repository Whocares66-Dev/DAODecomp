#include <windows.h>
#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct Data { unsigned length, capacity; volatile LONG refs; char text[1]; };
extern Data DAT_00C16D9C;
struct {
    Data* data;
    // Copies a byte string into a reference-counted allocation, or uses the empty string.
    // FUNCTION: 0x0090F320
    void* FUN_0090F320(const char* str, unsigned len) {
        if (!str) {
            data = &DAT_00C16D9C;
            InterlockedExchangeAdd(&DAT_00C16D9C.refs, 1);
        } else {
            data = (Data*)GMemory::Alloc(len + 16);
            memcpy(data->text, str, len);
            data->text[len] = 0;
            data->refs = 1;
            data->length = len;
            data->capacity = len;
        }
        return this;
    }
} object;
void* use(const char* s, unsigned n) { return object.FUN_0090F320(s,n); }
