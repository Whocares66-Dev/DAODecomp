#include <string.h>
namespace ECMemory {
    void* __cdecl AllocateInPool(unsigned int size, int poolId, const wchar_t* file, int line);
    void __cdecl operator_delete(void* p) throw();
}
void* __stdcall FUN_004C0930(unsigned int size);
namespace std {
class string {
public:
    int unk0;
    union { char buf[16]; char* ptr; } u;
    unsigned size;
    unsigned res;
    void* FUN_004C0930(unsigned int size);
    void _Copy(unsigned newsize, unsigned oldlen);
};
}

// FUNCTION: 0x004C0C40 std::string::_Copy
void std::string::_Copy(unsigned newsize, unsigned oldlen)
{
    unsigned newres = newsize | 0xf;
    if (newres > (unsigned)-2) {
        newres = newsize;
    } else if (newres / 3 < res / 2 && res <= (unsigned)-2 - res / 2) {
        newres = res + res / 2;
    }
    char* p;
    try {
        p = (char*)ECMemory::AllocateInPool(newres + 1, 1, L"ECSTRINGALLOC", -1);
    } catch (...) {
        newres = newsize;
        try {
            p = (char*)this->FUN_004C0930(newres + 1);
        } catch (...) {
            if (res >= 16)
                ECMemory::operator_delete(u.ptr);
            res = 15;
            size = 0;
            u.buf[0] = 0;
            throw;
        }
    }
    if (oldlen != 0) {
        const char* src = res >= 16 ? u.ptr : u.buf;
        memcpy_s(p, newres + 1, src, oldlen);
    }
    if (res >= 16)
        ECMemory::operator_delete(u.ptr);
    u.buf[0] = 0;
    u.ptr = p;
    res = newres;
    size = oldlen;
    (res >= 16 ? p : u.buf)[oldlen] = 0;
}
