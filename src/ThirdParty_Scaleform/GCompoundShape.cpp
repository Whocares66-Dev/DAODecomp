// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GCompoundShape.h"

// FUNCTION: 0x00947160 GCompoundShape::GCompoundShape
#pragma inline_depth(0)
GCompoundShape *ConstructEmptyCompoundShape(GCompoundShape *storage)
{
    return ::new (storage) GCompoundShape;
}
#pragma inline_depth()

// FUNCTION: 0x009D5830
void GCompoundShape::RemoveAll()
{
    MinX = 1.0f;
    Vertices.clear();
    MinY = 1.0f;
    Paths.clear();
    CurrPath = 0;
    MaxX = 0.0f;
    MinStyle = 0x7fffffff;
    MaxY = 0.0f;
    MaxStyle = -0x7fffffff;
}

// FUNCTION: 0x009D5940
void GCompoundShape::ScaleAndTranslate(GCoordType kx, GCoordType ky, GCoordType dx, GCoordType dy)
{
    unsigned i = 0;
    if (i < Vertices.size())
    {
        do
        {
            GPointType &point = Vertices[i];
            float x = point.x * kx;
            point.x = x + dx;
            float y = point.y * ky;
            point.y = y + dy;
            ++i;
        } while (i < Vertices.size());
    }
}

// FUNCTION: 0x009D6050
void GCompoundShape::BeginPath(int left, int right, int line, GCoordType x, GCoordType y)
{
    BeginPath(left, right, line);
    Vertices.push_back(GPointType(x, y));
    ++CurrPath->NumVertices;
}

// FUNCTION: 0x00947070 GPodBVector<GPointType,8>::allocateBlock
