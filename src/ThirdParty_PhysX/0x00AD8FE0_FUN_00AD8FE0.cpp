namespace ECMemory
{
void __cdecl Free(void *p);
}
extern void *DAT_00C3EC64;
extern int DAT_00C3EC58;

// FUNCTION: 0x00AD8FE0
void FUN_00AD8FE0()
{
    if (DAT_00C3EC64 != &DAT_00C3EC58)
    {
        ECMemory::Free(DAT_00C3EC64);
    }
}
