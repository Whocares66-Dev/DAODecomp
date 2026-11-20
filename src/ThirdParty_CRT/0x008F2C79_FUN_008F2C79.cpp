// Candidate for 0x008E90DC FUN_008E90DC. Check: python tools/daocheck.py <this fhandle>
// The original reads its argument at [ebp+8] with no frame set up: a naked function.

void __cdecl _unlock_fhandle(void *str);

// FUNCTION: 0x008F2C79
__declspec(naked) void __cdecl FUN_008E90DC(void)
{
    __asm {
        push dword ptr [ebp+8]
        call _unlock_fhandle
        pop ecx
        ret
    }
}
