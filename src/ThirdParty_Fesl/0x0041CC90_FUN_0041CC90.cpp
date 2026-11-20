// Clears the fields and returns the initialized object pointer.
// FUNCTION: 0x0041CC90
unsigned char* __fastcall FUN_0041CC90(unsigned char* p) {
    *(unsigned int*)(p + 0x50) = 0;
    *(unsigned int*)(p + 0x54) = 0;
    *p = 0;
    p[0x40] = 0;
    *(unsigned int*)(p + 0x60) = 0;
    *(unsigned int*)(p + 0x64) = 0;
    *(unsigned int*)(p + 0x58) = 0;
    *(unsigned int*)(p + 0x5c) = 0;
    return p;
}


