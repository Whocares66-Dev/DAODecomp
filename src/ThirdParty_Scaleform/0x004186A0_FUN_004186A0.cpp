// Function returns the first dword pointed to by its first dword, or zero.
// FUNCTION: 0x004186A0
int* __fastcall FUN_004186A0(volatile int** value) {
    volatile int* p = *value;
    if (p == 0)
        return 0;
    return (int*)*p;
}
