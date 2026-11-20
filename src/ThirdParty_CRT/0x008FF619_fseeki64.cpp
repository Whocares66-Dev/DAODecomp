struct FILE;
void __cdecl _lock_file(FILE*);
void __cdecl _unlock_file(FILE*);
int __cdecl _fseeki64_nolock(FILE*, __int64, int);
#pragma optimize("s", on)
// FUNCTION: 0x008FF619
int __cdecl _fseeki64(FILE* file, __int64 offset, int origin)
{
    int result;
    _lock_file(file);
    __try { result = _fseeki64_nolock(file, offset, origin); }
    __finally { _unlock_file(file); }
    return result;
}

