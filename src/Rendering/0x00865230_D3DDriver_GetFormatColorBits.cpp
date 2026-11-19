class D3DDriver {
public:
    static int GetFormatColorBits(int format);
};

// FUNCTION: 0x00865230
int D3DDriver::GetFormatColorBits(int format)
{
    switch (format) {
    case 0x14:
        return 8;
    case 0x15:
        return 8;
    case 0x16:
        return 8;
    case 0x17:
        return 5;
    case 0x18:
        return 5;
    case 0x19:
        return 5;
    case 0x1a:
        return 4;
    case 0x1b:
        return 2;
    case 0x1c:
        return 0;
    case 0x1d:
        return 2;
    case 0x1e:
        return 4;
    case 0x1f:
        return 10;
    case 0x20:
        return 8;
    case 0x21:
        return 0;
    case 0x22:
        return 0;
    case 0x23:
        return 10;
    case 0x24:
        return 0x10;
    default:
        return 0;
    }
}
