struct FILE;
int __cdecl flsall(int);
int __cdecl _fflush_nolock(FILE*);
void __cdecl _lock_file(FILE*);
void __cdecl _unlock_file(FILE*);

#pragma optimize("s", on)
// FUNCTION: 0x008E3B7E
int __cdecl fflush(FILE* file)
{
    if (file == 0)
        return flsall(0);
    _lock_file(file);
    int result;
    __try {
        result = _fflush_nolock(file);
    } __finally {
        _unlock_file(file);
    }
    return result;
}
