// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCompactor.h"

// Appends a quadratic Bezier segment to the current glyph contour, collapsing nearly collinear curves to LineTo.
// FUNCTION: 0x009D9FD0
void GFxFontCompactor::QuadTo(SInt16 cx, SInt16 cy, SInt16 ax, SInt16 ay)
{
    VertexType t;
    if (TmpContours.last().DataSize)
    {
        t = TmpVertices.last();
        t.x >>= 1;
        int cp = (cx - ax) * (ay - t.y) - (cy - ay) * (ax - t.x);
        if (cp < 0) cp = -cp;
        if (cp <= 5)
        {
            LineTo(ax, ay);
            return;
        }
    }
    t.x = SInt16((cx << 1) | 1);
    t.y = cy;
    TmpVertices.add(t);
    t.x = SInt16((ax << 1) | 1);
    t.y = ay;
    TmpVertices.add(t);
    TmpContours.last().DataSize += 2;
}
