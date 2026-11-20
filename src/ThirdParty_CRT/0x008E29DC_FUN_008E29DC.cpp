// Candidate for 0x008E90DC FUN_008E90DC. Check: python tools/daocheck.py <this file>
// The original reads its argument at [ebp+20] with no frame set up: a naked function.

void __cdecl _unlock_file(void *str);

// FUNCTION: 0x008E29DC
__declspec(naked) void __cdecl FUN_008E90DC(void)
{
    __asm {
        push dword ptr [ebp+20]
        call _unlock_file
        pop ecx
        ret
    }
}
