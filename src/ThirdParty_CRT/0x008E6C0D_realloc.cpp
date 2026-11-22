// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
extern int DAT_00c4dabc;
extern unsigned DAT_00c4daac;
extern HANDLE DAT_00c3f5d4;
extern int DAT_00c3f904;
extern "C" int __cdecl _callnewh(size_t);
extern "C" void __cdecl _lock(int);
extern "C" void __cdecl _unlock(int);
extern "C" void* __cdecl __sbh_find_block(void*);
extern "C" int __cdecl __sbh_resize_block(void*,void*,size_t);
extern "C" void* __cdecl __sbh_alloc_block(size_t);
extern "C" void __cdecl __sbh_free_block(void*,void*);
extern "C" int __cdecl _get_errno_from_oserr(unsigned long);
// FUNCTION: 0x008E6C0D
extern "C" void* __cdecl realloc(void* memory, size_t size)
{
    void* result;
    void* block;
    if (!memory) return malloc(size);
    if (!size) { free(memory); goto zero; }
    if (DAT_00c4dabc == 3) {
        do {
            result = 0;
            if (size <= 0xffffffe0) {
            _lock(4);
            __try {
                block = __sbh_find_block(memory);
                if (block) {
                    if (size <= DAT_00c4daac) {
                        if (__sbh_resize_block(block, memory, size)) result = memory;
                        else {
                            result = __sbh_alloc_block(size);
                            if (result) {
                                size_t n = *((size_t*)memory - 1) - 1;
                                if (n >= size) n = size;
                                memcpy(result, memory, n);
                                block = __sbh_find_block(memory);
                                __sbh_free_block(block, memory);
                            }
                        }
                    }
                    if (!result) {
                        if (!size) size = 1;
                        size = (size + 15) & ~15;
                        result = HeapAlloc(DAT_00c3f5d4, 0, size);
                        if (result) {
                            size_t n = *((size_t*)memory - 1) - 1;
                            if (n >= size) n = size;
                            memcpy(result, memory, n);
                            __sbh_free_block(block, memory);
                        }
                    }
                }
            } __finally { _unlock(4); }
            if (!block) {
                if (!size) size = 1;
                size = (size + 15) & ~15;
                result = HeapReAlloc(DAT_00c3f5d4, 0, memory, size);
            }
            if (result || !DAT_00c3f904) {
                if (!result) { if (!block) *_errno() = _get_errno_from_oserr(GetLastError()); else *_errno() = 12; }
                return result;
            }
            if (!_callnewh(size)) {
                { if (!block) *_errno() = _get_errno_from_oserr(GetLastError()); else *_errno() = 12; }
                return 0;
            }
            } else {
                _callnewh(size);
                *_errno() = 12;
                return 0;
            }
        } while (1);
    } else {
        do {
            if (size <= 0xffffffe0) {
            if (!size) size = 1;
            result = HeapReAlloc(DAT_00c3f5d4, 0, memory, size);
            if (result || !DAT_00c3f904) {
                if (!result) *_errno() = _get_errno_from_oserr(GetLastError());
                return result;
            }
            if (!_callnewh(size)) {
                *_errno() = _get_errno_from_oserr(GetLastError());
                return 0;
            }
            } else {
                _callnewh(size);
                *_errno() = 12;
                return 0;
            }
        } while (1);
    }
zero:
    return 0;
}
