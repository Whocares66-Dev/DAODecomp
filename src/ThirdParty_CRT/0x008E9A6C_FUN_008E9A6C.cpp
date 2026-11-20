void* __cdecl __iob_func(void);
void __cdecl _unlock_file2(int locktype, void* file);

#pragma optimize("s", on)
// Unlocks the second standard stream.
// FUNCTION: 0x008E9A6C
void FUN_008E9A6C(void)
{
    char* p = (char*)__iob_func();
    _unlock_file2(1, p + 0x20);
}
#pragma optimize("", on)
