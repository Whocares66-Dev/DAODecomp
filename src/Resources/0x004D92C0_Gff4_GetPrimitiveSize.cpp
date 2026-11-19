namespace Gff4 {
unsigned int GetPrimitiveSize(unsigned int type);
}

// FUNCTION: 0x004D92C0
unsigned int __cdecl Gff4::GetPrimitiveSize(unsigned int type)
{
    switch (type) {
    case 0:
        return 1;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 2;
    case 6:
        return 8;
    case 7:
        return 8;
    case 9:
        return 8;
    case 0x11:
        return 8;
    case 10:
        return 0x10;
    case 0xc:
        return 0x10;
    case 0xd:
        return 0x10;
    case 0xf:
        return 0x10;
    case 0x10:
        return 0x40;
    default:
        return 4;
    }
}
