// Candidate for 0x008EEA14 FUN_008EEA14. Check: python tools/daocheck.py <this file>

int __cdecl _fassign_l(int a, char* b, char* c, void* locale);

#pragma optimize("s", on)
// FUNCTION: 0x008EEA14
void __cdecl FUN_008EEA14(int param_1, char* param_2, char* param_3)
{
    _fassign_l(param_1, param_2, param_3, 0);
}
#pragma optimize("", on)
