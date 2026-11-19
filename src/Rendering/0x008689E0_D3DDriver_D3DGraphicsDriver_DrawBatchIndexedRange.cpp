namespace D3DDriver {
class D3DBatchIndex {
public:
    void DrawRange(int* stateCache, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
};

class D3DGraphicsDriver {
public:
    int pad0[0x1ac / 4];
    int stateCache;
    void DrawBatchIndexedRange(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10);
};
}

// FUNCTION: 0x008689E0
void D3DDriver::D3DGraphicsDriver::DrawBatchIndexedRange(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10)
{
    D3DBatchIndex* batch = (D3DBatchIndex*)p1;
    batch->DrawRange(&stateCache, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}
