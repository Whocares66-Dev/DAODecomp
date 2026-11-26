// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCompactor.h"

// Normalizes the most recently added glyph contour in GFxFontCompactor.
// FUNCTION: 0x009D9AC0
void GFxFontCompactor::normalizeLastContour()
{
    ContourType& c = TmpContours.last();
    VertexType v2 = TmpVertices.last();
    VertexType v1;
    if ((v2.x & 1) == 0)
    {
        v1 = TmpVertices[c.DataStart];
        if (v1.x == v2.x && v1.y == v2.y)
        {
            --c.DataSize;
            TmpVertices.removeLast();
        }
    }

    if (c.DataSize < 3)
    {
        TmpVertices.cutAt(c.DataStart);
        TmpContours.removeLast();
        return;
    }

    unsigned start = 0;
    int minX = TmpVertices[c.DataStart].x >> 1;
    int minY = TmpVertices[c.DataStart].y;
    unsigned i;
    for (i = 1; i < c.DataSize; ++i)
    {
        v1 = TmpVertices[c.DataStart + i];
        if (v1.x & 1)
        {
            ++i;
        }
        else
        {
            if (v1.y < minY)
            {
                minY = v1.y;
                start = i;
            }
            else if (v1.y == minY && (v1.x >> 1) < minX)
            {
                minX = v1.x;
                start = i;
            }
        }
    }

    if (start == 0)
        return;

    TmpVertices2.removeAll();
    v1 = TmpVertices[c.DataStart + start];
    v1.x &= ~1;
    TmpVertices2.add(v1);

    for (i = 1; i < c.DataSize; ++i)
    {
        ++start;
        v1 = TmpVertices[c.DataStart + start % c.DataSize];
        if (v1.x & 1)
        {
            ++start;
            ++i;
            v2 = TmpVertices[c.DataStart + start % c.DataSize];
            TmpVertices2.add(v1);
            TmpVertices2.add(v2);
        }
        else
        {
            if ((TmpVertices2.last().x & ~1) != (v1.x & ~1) || v1.y != TmpVertices2.last().y)
            {
                TmpVertices2.add(v1);
            }
        }
    }

    TmpVertices.cutAt(c.DataStart);
    for (i = 0; i < TmpVertices2.size(); ++i)
    {
        TmpVertices.add(TmpVertices2[i]);
    }
    c.DataSize = TmpVertices2.size();
}
