#include <string.h>

struct GMemory {
    static void* __stdcall Alloc(unsigned int size);
    static void __stdcall Free(void* ptr);
};

struct WideBuf {
    wchar_t* data;
    unsigned int length;
    wchar_t* inlineBuf;
    unsigned int capacity;

    bool Resize(unsigned int n);
};

// Sets the length of a wide-character buffer, reallocating when growing past capacity.
// FUNCTION: 0x0090F160
bool WideBuf::Resize(unsigned int n)
{
    if (n > length && n >= capacity) {
        wchar_t* p = (wchar_t*)GMemory::Alloc(n * 2 + 2);
        if (p) {
            if (data)
                memcpy(p, data, length * 2 + 2);
            p[n] = 0;
            if (data != inlineBuf && data)
                GMemory::Free(data);
            data = p;
            length = n;
            return true;
        }
        return false;
    }
    if (data)
        data[n] = 0;
    length = n;
    return true;
}
