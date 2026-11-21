#include <string.h>

__forceinline void Copy(char* d, const char* s, unsigned off, unsigned n) { if(s) strncpy(d,s,n); else d[off]=0; }
// Initializes a type tag, three bounded strings, and a flag.
// FUNCTION: 0x004320C0
void* __fastcall FUN_004320C0(void* self, void*, const char* a, const char* b, const char* c, char flag)
{
    char* p = (char*)self;
    *(int*)p = 2;
    Copy(a ? p+4 : p, a, 4, 0x80);
    Copy(b ? p+0x84 : p, b, 0x84, 0x20);
    Copy(c ? p+0xa4 : p, c, 0xa4, 0x400);
    p[0x4a4] = flag;
    return self;
}
