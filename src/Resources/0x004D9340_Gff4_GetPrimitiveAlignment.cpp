struct Gff4 {
    static unsigned int GetPrimitiveAlignment(unsigned int type);
};

// FUNCTION: 0x004D9340
unsigned int __cdecl Gff4::GetPrimitiveAlignment(unsigned int type)
{
    switch (type) {
    case 0: return 1;
    case 1: return 1;
    case 2: return 2;
    case 3: return 2;
    case 4: return 4;
    case 5: return 4;
    case 6: return 8;
    case 7: return 8;
    case 8: return 4;
    case 9: return 8;
    case 10: return 16;
    case 11: return 4;
    case 12: return 16;
    case 13: return 16;
    case 14: return 4;
    case 15: return 16;
    case 16: return 16;
    case 17: return 4;
    }
    return 4;
}
