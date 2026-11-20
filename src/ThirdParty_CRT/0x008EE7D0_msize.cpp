#include <stddef.h>
typedef void *HANDLE;
extern "C" __declspec(dllimport) unsigned long __stdcall HeapSize(HANDLE, unsigned long, const void *);

extern "C" int * __cdecl _errno(void);
extern "C" void __cdecl _invalid_parameter(const wchar_t *, const wchar_t *, const wchar_t *, unsigned int, uintptr_t);
extern "C" void __cdecl _lock(int);
extern "C" void __cdecl _unlock(int);
extern "C" int * __cdecl __sbh_find_block(void *);
extern "C" int __active_heap;
extern "C" HANDLE _crtheap;

#pragma optimize("sy", on)
// FUNCTION: 0x008EE7D0
size_t __cdecl _msize(void *pblock)
{
    size_t retval;
    int *pheader;

    {
        int _Expr_val = !!(pblock != NULL);
        if (!(_Expr_val)) {
            *_errno() = 22;
            _invalid_parameter(0, 0, 0, 0, 0);
            return (size_t)-1;
        }
    }

    if (__active_heap == 3) {
        _lock(4);
        __try {
            if ((pheader = __sbh_find_block(pblock)) != NULL) {
                retval = (size_t)(*(((int *)pblock) - 1)) - 9;
            }
        }
        __finally {
            _unlock(4);
        }
        if (pheader == NULL)
            retval = (size_t)HeapSize(_crtheap, 0, pblock);
    }
    else
        retval = (size_t)HeapSize(_crtheap, 0, pblock);
    return retval;
}
