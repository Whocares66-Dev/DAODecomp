struct FILE;
void __cdecl _lock_file(FILE*);
void __cdecl _unlock_file(FILE*);
__int64 __cdecl _ftelli64_nolock(FILE*);

#pragma optimize("s", on)
// FUNCTION: 0x008FF536
__int64 __cdecl _ftelli64(FILE* file)
{
    __int64 result;
    _lock_file(file);
    __try {
        result = _ftelli64_nolock(file);
    } __finally {
        _unlock_file(file);
    }
    return result;
}

