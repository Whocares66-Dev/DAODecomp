typedef void (__thiscall *IO)(void*, void*, int);
// Transfers a two-byte value, reversing its byte order when requested.
// FUNCTION: 0x00A0DF50
unsigned* __cdecl FUN_00A0DF50(unsigned* p, unsigned short* value)
{
    unsigned* result = p;
    if (!*((char*)result + 12)) return result;
    bool writing = result[1] == 4 || result[1] == 2 || result[1] == 3;
    if (writing) {
        if (1 == result[2]) {
            unsigned temp = *value;
            unsigned i = 0, j = 1;
            do {
                ((char*)&temp)[i] ^= ((char*)&temp)[j];
                ((char*)&temp)[j] ^= ((char*)&temp)[i];
                ((char*)&temp)[i] ^= ((char*)&temp)[j];
                ++i; --j;
            } while (i < j);
            (*(IO**)(void*)result[0])[5]((void*)result[0], &temp, 2);
            return result;
        }
        (*(IO**)(void*)result[0])[5]((void*)result[0], value, 2);
        return result;
    }
    (*(IO**)(void*)result[0])[4]((void*)result[0], value, 2);
    if (1 == result[2]) {
        unsigned i = 0, j = 1;
        do {
            ((char*)value)[i] ^= ((char*)value)[j];
            ((char*)value)[j] ^= ((char*)value)[i];
            ((char*)value)[i] ^= ((char*)value)[j];
            ++i; --j;
        } while (i < j);
    }
    return result;
}



