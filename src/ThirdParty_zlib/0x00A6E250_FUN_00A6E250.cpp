namespace ECMemory { void __cdecl Free(void* p); }

// FUNCTION: 0x00A6E250
void __cdecl FUN_00A6E250(void* unknown, void* p)
{
    ECMemory::Free(p);
}
