// Searches a hash bucket chain for a pointer.
// FUNCTION: 0x0097C0A0
unsigned __fastcall FUN_0097C0A0(unsigned** self, void*, unsigned** key, unsigned index)
{
    unsigned* table = *self;
    unsigned result = index;
    unsigned* entry = table + 2 + result * 3;
    if (entry[0] != (unsigned)-2 && ((*(unsigned*)(entry[1] + 0x10) & table[1]) == index)) {
        while (((*(unsigned*)(entry[1] + 0x10) & table[1]) != index) || ((unsigned*)entry[1] != *key)) {
            result = entry[0];
            if (result == (unsigned)-1) return (unsigned)-1;
            entry = table + 2 + result * 3;
        }
        return result;
    }
    return (unsigned)-1;
}
