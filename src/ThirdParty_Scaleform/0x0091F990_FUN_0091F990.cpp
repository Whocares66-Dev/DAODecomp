// Calls FUN_00983360 when the byte at the first argument (ecx) is 5 or more.
void FUN_00983360();

// FUNCTION: 0x0091F990
void __fastcall FUN_0091F990(unsigned char* p)
{
    if (*p >= 5)
        FUN_00983360();
}
