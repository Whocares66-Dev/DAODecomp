// XOR-folds eight 32-bit words and mixes the result.
// FUNCTION: 0x00917DE0
unsigned __fastcall FUN_00917DE0(unsigned char* p)
{
    unsigned value = *(unsigned*)(p + 0x2c) ^ *(unsigned*)(p + 0x28) ^
        *(unsigned*)(p + 0x24) ^ *(unsigned*)(p + 0x20) ^
        *(unsigned*)(p + 0x1c) ^ *(unsigned*)(p + 0x18) ^
        *(unsigned*)(p + 0x14) ^ *(unsigned*)(p + 0x10);
    return (value >> 7) ^ value;
}
