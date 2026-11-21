namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int unk0;
    int renderStateValueTable[0x33];
    int samplerStateValueTable[11];
    void InitStateValueTables();
};
}

// FUNCTION: 0x00868210
void D3DDriver::D3DGraphicsDriver::InitStateValueTables()
{
    int one = 1;
    int two = 2;
    int three = 3;
    int four = 4;
    int five = 5;
    int seven = 7;
    renderStateValueTable[0] = 0;
    renderStateValueTable[1] = one;
    renderStateValueTable[2] = two;
    renderStateValueTable[3] = one;
    renderStateValueTable[4] = two;
    renderStateValueTable[5] = three;
    renderStateValueTable[6] = one;
    renderStateValueTable[7] = two;
    renderStateValueTable[8] = one;
    renderStateValueTable[9] = two;
    renderStateValueTable[10] = three;
    renderStateValueTable[11] = four;
    renderStateValueTable[12] = five;
    renderStateValueTable[13] = 6;
    renderStateValueTable[14] = seven;
    renderStateValueTable[15] = 8;
    renderStateValueTable[16] = 9;
    renderStateValueTable[17] = 10;
    renderStateValueTable[18] = 11;
    renderStateValueTable[21] = 14;
    renderStateValueTable[22] = 15;
    renderStateValueTable[23] = one;
    renderStateValueTable[24] = two;
    renderStateValueTable[25] = three;
    renderStateValueTable[26] = one;
    renderStateValueTable[27] = two;
    renderStateValueTable[28] = three;
    renderStateValueTable[29] = four;
    renderStateValueTable[30] = five;
    renderStateValueTable[31] = 6;
    renderStateValueTable[32] = seven;
    renderStateValueTable[33] = 8;
    renderStateValueTable[34] = 0;
    renderStateValueTable[35] = one;
    renderStateValueTable[36] = two;
    renderStateValueTable[37] = three;
    renderStateValueTable[38] = one;
    renderStateValueTable[39] = two;
    renderStateValueTable[40] = three;
    renderStateValueTable[41] = four;
    renderStateValueTable[42] = five;
    renderStateValueTable[43] = 6;
    renderStateValueTable[44] = seven;
    renderStateValueTable[45] = 8;
    renderStateValueTable[46] = one;
    renderStateValueTable[47] = two;
    renderStateValueTable[48] = three;
    renderStateValueTable[49] = four;
    renderStateValueTable[50] = five;
    samplerStateValueTable[0] = one;
    samplerStateValueTable[1] = two;
    samplerStateValueTable[2] = three;
    samplerStateValueTable[3] = four;
    samplerStateValueTable[4] = five;
    samplerStateValueTable[5] = 0;
    samplerStateValueTable[6] = one;
    samplerStateValueTable[7] = two;
    samplerStateValueTable[8] = three;
    samplerStateValueTable[9] = 6;
    samplerStateValueTable[10] = seven;
}
