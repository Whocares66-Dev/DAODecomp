// FUNCTION: 0x00401B90
unsigned short* __cdecl wmemset(unsigned short* dest, unsigned short value, unsigned int count)
{
    unsigned short* result = dest;
    if (count > 0) {
        while (count != 0) {
            *dest++ = value;
            --count;
        }
    }
    return result;
}
