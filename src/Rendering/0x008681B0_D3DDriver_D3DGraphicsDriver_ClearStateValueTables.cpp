namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int unk0;
    int renderStateValueTable[0x33];
    int samplerStateValueTable[11];
    void ClearStateValueTables();
};
}

// FUNCTION: 0x008681B0
void D3DDriver::D3DGraphicsDriver::ClearStateValueTables()
{
    for (int i = 0; i < 0x33; ++i)
        renderStateValueTable[i] = 0;
    for (int i = 0; i < 11; ++i)
        samplerStateValueTable[i] = 0;
}
