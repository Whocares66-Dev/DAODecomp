namespace D3DDriver {
class D3DBatch {
public:
    void DrawRange(void* stateCache, int a2, int a3, int a4, int a5, int a6, int a7);
};

class D3DGraphicsDriver {
public:
    int pad0[0x1ac / 4];
    int stateCache;
    void DrawBatchRange(D3DBatch* batch, int p2, int p3, int p4, int p5, int p6, int p7);
};
}

// FUNCTION: 0x008689A0
void D3DDriver::D3DGraphicsDriver::DrawBatchRange(D3DBatch* batch, int p2, int p3, int p4, int p5, int p6, int p7)
{
    batch->DrawRange(&stateCache, p2, p3, p4, p5, p6, p7);
}
