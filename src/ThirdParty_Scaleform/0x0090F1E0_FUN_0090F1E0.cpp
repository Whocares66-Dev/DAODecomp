// Candidate for 0x0090F1E0 FUN_0090F1E0. Check: python tools/daocheck.py <this file>
// Copies count*2+2 bytes from src into the buffer at *this, when the member FUN_0090F160 accepts count
// (count == -1 means: take the length from FUN_0091F8A0(src)).
#include <string.h>

unsigned int __cdecl FUN_0091F8A0(const void* src);

// Stand-in class: owner of the buffer pointer at +0x0. Class name unknown.
class Owner0090F1E0 {
public:
    void* buffer;                              // +0x0
    char FUN_0090F160(unsigned int n);
    void FUN_0090F1E0(const void* src, unsigned int count);
};

// FUNCTION: 0x0090F1E0
void Owner0090F1E0::FUN_0090F1E0(const void* src, unsigned int count)
{
    if (count == 0xffffffff) {
        count = FUN_0091F8A0(src);
    }
    if (FUN_0090F160(count) != 0 && count != 0) {
        memcpy(this->buffer, src, count * 2 + 2);
    }
}
