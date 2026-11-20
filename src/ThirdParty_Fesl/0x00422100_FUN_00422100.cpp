extern int DAT_00AE1A28;
// Initializes the fields and embedded dispatch table.
// FUNCTION: 0x00422100
unsigned char* __fastcall FUN_00422100(unsigned char* p) {
    *(int**)(p + 0x20) = &DAT_00AE1A28;
    p[0x28] = 0;
    p[0x48] = 0;
    *(int*)(p + 0x68) = 0;
    *(int*)(p + 0x24) = 0;
    p[0] = 0;
    return p;
}
