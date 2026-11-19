class ScriptArray {
public:
    static int ElementType(int type);
};

// FUNCTION: 0x00A2D010
int ScriptArray::ElementType(int type)
{
    int iVar1;

    iVar1 = type - 0x40;
    switch (type) {
    case 0x40:
        return 3;
    case 0x41:
        return 4;
    case 0x42:
        return 5;
    case 0x44:
        return 0x60;
    case 0x43:
        return 6;
    default:
        iVar1 = type;
        break;
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        break;
    }
    return iVar1;
}
