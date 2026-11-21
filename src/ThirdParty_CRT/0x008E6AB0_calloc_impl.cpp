// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
#include <string.h>
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, unsigned);
extern "C" void __cdecl _lock(int);
extern "C" void __cdecl _unlock(int);
extern "C" void* __cdecl __sbh_alloc_block(size_t);
extern "C" int __cdecl _callnewh(size_t);
extern HANDLE DAT_00C3F5D4;
extern int DAT_00C3F904;
extern unsigned DAT_00C4DAAC;
extern int DAT_00C4DABC;
// FUNCTION: 0x008E6AB0
void* __cdecl _calloc_impl(size_t count, size_t size, int* err)
{
    void* p;
    size_t size_orig;
    if (count > 0) {
        int valid = size <= 0xffffffe0u / count;
        if (!valid) {
            *_errno() = 12;
            _invalid_parameter(0,0,0,0,0);
            return 0;
        }
    }
    size_orig = size = count * size;
    if (size == 0) size = 1;
    for (;;) {
        p = 0;
        if (size <= 0xffffffe0u) {
            if (DAT_00C4DABC == 3) {
                size = (size + 15) & ~15u;
                if (size_orig <= DAT_00C4DAAC) {
                    _lock(4);
                    __try { p = __sbh_alloc_block(size_orig); }
                    __finally { _unlock(4); }
                    if (p) memset(p, 0, size_orig);
                }
            }
            if (!p) p = HeapAlloc(DAT_00C3F5D4, HEAP_ZERO_MEMORY, size);
        }
        if (p || !DAT_00C3F904) {
            if (!p) {
                if (err) *err = 12;
            }
            return p;
        }
        if (!_callnewh(size)) {
            if (err) *err = 12;
            return 0;
        }
    }
}
