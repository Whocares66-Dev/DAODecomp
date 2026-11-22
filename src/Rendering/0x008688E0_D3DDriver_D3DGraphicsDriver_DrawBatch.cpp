#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {



class D3DBatch {
public:
    virtual void vf0();
    virtual int vf1();
    virtual void vf2();
    virtual int vf3();
    virtual void vf4();
    virtual int vf5();
    virtual void vf6();
    virtual int vf7();
    virtual void vf8();
    virtual int vf9();
    virtual void vf10();
    virtual int vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15(D3DStateCache* cache, int a, int b, int c, int d);
    int pad0[(0x18 - 4) / 4];
    bool indexed;
};

class D3DGraphicsDriver {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void DrawBatch(D3DBatch* batch, int p2, int p3, int p4, int p5);
    virtual void DrawBatchRange(D3DBatch* batch, int p2, int p3, int p4, int p5, int p6, int p7);
    virtual void DrawBatchIndexedRange(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10);
    int pad0[(0x1ac - 4) / 4];
    D3DStateCache stateCache;
};

}

// FUNCTION: 0x008688E0
void D3DDriver::D3DGraphicsDriver::DrawBatch(D3DBatch* batch, int p2, int p3, int p4, int p5)
{
    if (batch->vf1() & 0x10) {
        if (batch->indexed) {
            DrawBatchIndexedRange((int)batch, batch->vf5(), batch->vf11(), batch->vf9(), batch->vf7(), batch->vf3(), p2, p3, p4, p5);
            return;
        }
        DrawBatchRange(batch, batch->vf5(), batch->vf3(), p2, p3, p4, p5);
        return;
    }
    batch->vf15(&stateCache, p2, p3, p4, p5);
}
