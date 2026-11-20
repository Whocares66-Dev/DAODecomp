// Returns one of two unsigned 16-bit fields as a floating-point value.
// FUNCTION: 0x00972610
float __fastcall FUN_00972610(unsigned int* p)
{
    unsigned char flag = (unsigned char)(*p >> 31);
    float value;
    if (flag & 1)
        value = (float)*(unsigned short*)((char*)p + 0x1a);
    else
        value = (float)*(unsigned short*)((char*)p + 0x26);
    return value;
}
