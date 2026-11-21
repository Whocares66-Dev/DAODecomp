#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <intrin.h>
extern "C" void _lock(int);
extern "C" void _unlock(int);
extern "C" char* _getenv_helper_nolock(const char*);
extern "C" void _invalid_parameter(const wchar_t*,const wchar_t*,const wchar_t*,unsigned int, unsigned int);
extern "C" void _invoke_watson(const wchar_t*,const wchar_t*,const wchar_t*,unsigned int, unsigned int);
#pragma optimize("s", on)
#pragma function(strlen)
// FUNCTION: 0x00906775
int dupenv_s_candidate(char** buffer, size_t* size, const char* name) {
    int result;
    _lock(7);
    __try {
        int valid = buffer != 0; _ReadWriteBarrier(); if (!valid) { *_errno() = EINVAL; _invalid_parameter(0,0,0,0,0); result = EINVAL; __leave; }
        *buffer = 0;
        if (size) *size = 0;
        valid = name != 0; _ReadWriteBarrier(); if (!valid) {

            *_errno() = EINVAL;
            _invalid_parameter(0,0,0,0,0);
            result = EINVAL;
            __leave;
        }
        char* value = _getenv_helper_nolock(name);
        if (value) {
            size_t length = strlen(value) + 1;
            *buffer = (char*)calloc(length, 1);
            if (!*buffer) { *_errno() = ENOMEM; result = *_errno(); __leave; }
            int status = strcpy_s(*buffer, length, value); _ReadWriteBarrier(); if (status != 0) _invoke_watson(0,0,0,0,0);
            if (size) *size = length;
        }
        result = 0;
    } __finally { _unlock(7); }
    return result;
}



