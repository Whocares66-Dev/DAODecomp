class ScriptVariableTable {
public:
    static unsigned char __stdcall GetTypeForSaveLabel(unsigned int label);
};

// FUNCTION: 0x00702510
unsigned char __stdcall ScriptVariableTable::GetTypeForSaveLabel(unsigned int label)
{
    if (label == 0x31495653) {
        return 1;
    }
    if (label == 0x31465653) {
        return 2;
    }
    if (label == 0x31535653) {
        return 3;
    }
    if (label == 0x314f5653) {
        return 4;
    }
    char c = (char)(label != 0x31525653);
    c = c - 1;
    return (unsigned char)(c & 0xc);
}
