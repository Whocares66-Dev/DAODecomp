#include <new>
struct LineStylePlacement
{
};
__forceinline void *operator new(size_t, void *p, LineStylePlacement) throw()
{
    return p;
}
#include "GFxLineStyle.h" // verified class header (tools/adopt.py)
class FUN_009CF450
{
  public:
    char data[40];
    FUN_009CF450 *Init(unsigned char *);
};

class GFxArrayData
{
  public:
    void *data;
    unsigned size, capacity;
    void FUN_009478A0(unsigned);
    void FUN_00947970(unsigned);
};
class GFxConstShapeWithStyles
{
  public:
    char pad[0x38];
    FUN_009CF450 *fills;
    GFxLineStyle *lines;
    unsigned fillCount, lineCount;
    void FUN_00949740(int, int, int, int, GFxArrayData *, GFxArrayData *, void *);
    void FUN_0094CC10(int, int, int, int);
};
// Copies fill and line styles from temporary arrays.
// FUNCTION: 0x0094CC10
void GFxConstShapeWithStyles::FUN_0094CC10(int a, int b, int c, int d)
{
    GFxArrayData fillsTmp = {0, 0, 0};
    GFxArrayData linesTmp = {0, 0, 0};
    FUN_00949740(a, b, c, d, &fillsTmp, &linesTmp, 0);
    unsigned i = 0;
    if (fillsTmp.size)
    {
        fillCount = fillsTmp.size;
        fills = (FUN_009CF450 *)GMemory::Alloc(fillCount * 40);
        if (i < fillCount)
        {
            FUN_009CF450 *p = fills;
            int delta = (int)fillsTmp.data - (int)fills;
            do
            {
                if (p)
                    p->Init((unsigned char *)((int)p + delta));
                ++i;
                ++p;
            } while (i < fillCount);
        }
    }
    i = 0;
    if (linesTmp.size)
    {
        lineCount = linesTmp.size;
        lines = (GFxLineStyle *)GMemory::Alloc(lineCount * 24);
        if (i < lineCount)
        {
            GFxLineStyle *p = lines;
            int delta = (int)linesTmp.data - (int)lines;
            do
            {
                if (p)
                    new (p, LineStylePlacement()) GFxLineStyle(*(GFxLineStyle *)((int)p + delta));
                ++i;
                ++p;
            } while (i < lineCount);
        }
    }
    linesTmp.FUN_00947970(0);
    if (linesTmp.data)
        GMemory::Free(linesTmp.data);
    fillsTmp.FUN_009478A0(0);
    if (fillsTmp.data)
        GMemory::Free(fillsTmp.data);
}
