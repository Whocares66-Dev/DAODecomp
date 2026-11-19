class D3DDriver {
public:
    static unsigned GetFormatStencilBits(unsigned format);
};

// FUNCTION: 0x00865310
unsigned D3DDriver::GetFormatStencilBits(unsigned format)
{
    switch (format) {
    case 70:
    case 71:
    case 77:
    case 80:
    case 82:
        return 0;
    case 73:
        return 1;
    case 79:
        return 4;
    case 75:
    case 83:
        return 8;
    case 72:
    case 74:
    case 76:
    case 78:
    case 81:
    default:
        return 0;
    }
}
