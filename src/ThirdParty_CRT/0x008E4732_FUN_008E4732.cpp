// Candidate for 0x008E4732 FUN_008E4732. Check: python tools/daocheck.py <this file>

void* __cdecl __iob_func(void);
void __cdecl _unlock_file2(int locktype, void* file);

#pragma optimize("s", on)
// FUNCTION: 0x008E4732
void FUN_008E4732(void)
{
    char* p = (char*)__iob_func();
    _unlock_file2(1, p + 0x20);
}
#pragma optimize("", on)
