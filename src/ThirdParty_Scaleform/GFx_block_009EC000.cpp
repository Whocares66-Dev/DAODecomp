// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxEdgeAAGen.h"
#include "gfx/GFxEdgeAAGenerator_VertexCollector.h"

// FUNCTION: 0x009EC480
GFxEdgeAAGenerator_VertexCollector::GFxEdgeAAGenerator_VertexCollector(GFxVertexArray *vertices, UInt count)
    : NewVertices(*vertices)
{
    NewVertices.Resize(count);
    UsedVertices.resize(count);
    for (UInt i = 0; i < UsedVertices.size(); ++i)
        UsedVertices[i] = ~0u;
}

// FUNCTION: 0x009EC340
UInt GFxEdgeAAGenerator_VertexCollector::AssignFactor(UInt index, UInt32 factor)
{
    GFxVertexRef vertex = NewVertices[index];
    if (UsedVertices[index] == ~0u)
    {
        UsedVertices[index] = index;
        vertex.SetFactor(factor);
        return index;
    }
    if (vertex.GetFactor() == factor)
        return index;
    while (UsedVertices[index] != index)
    {
        index = UsedVertices[index];
        if (NewVertices[index].GetFactor() == factor)
            return index;
    }
    vertex = NewVertices[index];
    UInt32 color = vertex.GetColor();
    Float x, y;
    vertex.GetXY(&x, &y);
    UsedVertices[index] = NewVertices.GetSize();
    UInt next = NewVertices.GetSize();
    UsedVertices.push_back(next);
    vertex = NewVertices.AppendVertex();
    vertex.InitVertex(x, y, color);
    vertex.SetFactor(factor);
    return next;
}

// Batches edge-AA triangles by fill and assigns factors to their shared vertices.
// FUNCTION: 0x009EC4E0
UInt GFxEdgeAAGenerator::GenerateTexturedMeshes(GFxVertexArray *vertices, GTL::garray<GFxMesh> *meshes, Float scale)
{
    GFxEdgeAAGenerator_VertexCollector collector(vertices, EdgeAA.GetNumVertices());
    bool hasColor = false;
    for (UInt i = 0; i < EdgeAA.GetNumVertices(); ++i)
    {
        const GEdgeAA::VertexType &src = EdgeAA.GetVertex(i);
        GFxVertexRef dst = (*vertices)[i];
        dst.InitVertex(src.x * scale, src.y * scale);
        if (src.id == -1)
            dst.SetFactor(0);
        else
        {
            int fill = src.id & ~StyleTextureBit;
            if (fill >= (int)FillsNum)
                dst.SetColor(~0u);
            else if (pFills[fill].IsSolidFill())
            {
                GColor color = pFills[fill].GetColor();
                UInt32 original = color.Raw;
                color.SetBlue((UByte)(original >> 16));
                color.SetRed((UByte)original);
                dst.SetColor(color.Raw);
                hasColor = true;
            }
            dst.SetFactor(0xff000000);
        }
    }
    UpdateEdgeAATriangleColors(vertices);
    int lastStyle1 = -1, lastStyle2 = -1, lastStyle3 = -1;
    UInt meshCount = 0;
    for (UInt i = 0; i < EdgeAA.GetNumTriangles(); ++i)
    {
        const GEdgeAA::TriangleType &tri = EdgeAA.GetTriangle(i);
        const GEdgeAA::VertexType &corner1 = EdgeAA.GetVertex(tri.v1);
        const GEdgeAA::VertexType &corner2 = EdgeAA.GetVertex(tri.v2);
        const GEdgeAA::VertexType &corner3 = EdgeAA.GetVertex(tri.v3);
        bool texture1 = ((corner1.id & StyleTextureBit) && corner1.id != -1);
        bool texture2 = ((corner2.id & StyleTextureBit) && corner2.id != -1);
        bool texture3 = ((corner3.id & StyleTextureBit) && corner3.id != -1);
        bool textured = texture1 | texture2 | texture3;
        if ((lastStyle1 != corner1.id && texture1) || (lastStyle2 != corner2.id && texture2) ||
            (lastStyle3 != corner3.id && texture3) || i == 0)
        {
            GRenderer::GouraudFillType type = GRenderer::GFill_Color;
            if (textured)
            {
                type = hasColor ? GRenderer::GFill_1TextureColor : GRenderer::GFill_1Texture;
                if (texture1 && texture2 && texture3 && (corner3.id != corner2.id || corner3.id != corner1.id))
                    type = GRenderer::GFill_2Texture;
            }
            bool reuseMesh = false;
            if (type == GRenderer::GFill_1TextureColor || type == GRenderer::GFill_1Texture ||
                type == GRenderer::GFill_2Texture)
            {
                bool lastStyle1IsTexture = ((lastStyle1 & StyleTextureBit) && lastStyle1 != -1);
                if (lastStyle3 == corner3.id &&
                    (lastStyle1 == corner1.id || corner1.id == corner3.id ||
                     (type == GRenderer::GFill_1TextureColor && (!texture1 || !lastStyle1IsTexture))))
                {
                    if (texture2)
                    {
                        if (corner2.id == corner3.id || corner2.id == corner1.id)
                        {
                            bool lastStyle2IsTexture = (lastStyle2 & StyleTextureBit) && lastStyle2 != -1;
                            if (!lastStyle2IsTexture)
                                reuseMesh = true;
                            else if (lastStyle2 == corner3.id || lastStyle2 == corner1.id ||
                                     type != GRenderer::GFill_2Texture)
                                reuseMesh = true;
                        }
                    }
                    else if (!lastStyle1IsTexture && lastStyle1 == lastStyle3)
                        reuseMesh = true;
                }
            }
            // A reused mesh still advances the style history for the next triangle.
            lastStyle1 = corner1.id;
            lastStyle2 = corner2.id;
            lastStyle3 = corner3.id;
            if (!reuseMesh)
            {
                meshes->resize(meshes->size() + 1);
                ++meshCount;
                meshes->back().SetGouraudFillType(type);
                switch (type)
                {
                case GRenderer::GFill_1Texture:
                case GRenderer::GFill_1TextureColor: {
                    UInt primary = (lastStyle3 == -1 ? ~0u : (lastStyle3 & ~StyleTextureBit));
                    meshes->back().SetEdgeAAStyles(1, primary, ~0u, ~0u);
                    break;
                }
                case GRenderer::GFill_2Texture: {
                    int second = lastStyle3 == lastStyle2 ? lastStyle1 : lastStyle2;
                    UInt secondary = (second == -1 ? ~0u : (second & ~StyleTextureBit));
                    UInt primary = (lastStyle3 == -1 ? ~0u : (lastStyle3 & ~StyleTextureBit));
                    meshes->back().SetEdgeAAStyles(2, primary, secondary, ~0u);
                    break;
                }
                default:
                    meshes->back().SetEdgeAAStyles(0, ~0u, ~0u, ~0u);
                }
            }
        }
        if (textured)
        {
            UInt index1 = tri.v1, index2 = tri.v2, index3 = tri.v3;
            UInt32 factor1 = collector[index1].GetFactor() & 0xff000000;
            UInt32 factor2 = collector[index2].GetFactor() & 0xff000000;
            UInt32 factor3 = collector[index3].GetFactor() & 0xff000000;
            if (texture3)
            {
                factor3 |= 0xffffff;
                if (corner2.id == corner3.id || corner2.id == -1)
                {
                    factor2 |= 0xffffff;
                    if (corner1.id == corner2.id || corner1.id == -1)
                        factor1 |= 0xffffff;
                }
                else if (corner1.id == corner3.id || corner1.id == -1)
                    factor1 |= 0xffffff;
            }
            index1 = collector.AssignFactor(index1, factor1);
            index2 = collector.AssignFactor(index2, factor2);
            index3 = collector.AssignFactor(index3, factor3);
            meshes->back().AddTriangle((UInt16)index1, (UInt16)index2, (UInt16)index3);
        }
        else
        {
            UInt index1 = tri.v1, index2 = tri.v2, index3 = tri.v3;
            meshes->back().AddTriangle((UInt16)index1, (UInt16)index2, (UInt16)index3);
        }
    }
    return meshCount;
}

#include <string.h>

struct Dest;
struct Entry
{
    float x, y;
    int color;
};
struct Color
{
    char flag;
    char pad[3];
    unsigned value;
    char rest[32];
};
struct Renderer
{
    virtual void f0();
    virtual void Set(void *, float, float, int);
    virtual void f8();
    virtual void fC();
    virtual void SetColor(void *, unsigned);
    virtual void SetOther(void *, unsigned);
};
struct Format
{
    int unk0;
    int stride;
    Renderer *renderer;
};
struct ArrayData
{
    int unk0, unk4;
    char *data;
    Format *format;
    void FUN_009E33E0(unsigned);
};
// The unnamed resize helper consumes ecx and one stack argument; edx is unused.
class Owner
{
  public:
    unsigned count;
    char pad4[8];
    Entry **chunks;
    char pad10[0x74];
    Color *colors;
    int colorCount;
    char pad8c[4];
    unsigned color;
    void Fill(void *, Dest *);
    bool FUN_009EC010(ArrayData *, Dest *, float);
};
// Builds scaled entries and assigns their colors before filling the
// destination.

// Constructor: zeroes 52 floats and 11 flag bytes.
struct FUN_009ECBB0_State
{
    float f[52];
    bool b[11];
    FUN_009ECBB0_State();
};

#include "gfx/GMemory.h"

struct PageTable
{
    int unk0;
    int count;
    unsigned int capacity;
    void **pages;
    int growBy;

    void FUN_009EDA30(unsigned int index);
};

// Allocates a 0x300-byte page at slot `index`, growing the page pointer table
// first if needed.

struct Value
{
    float x, y;
    unsigned z;
};
struct Buffer
{
    unsigned count, capacity;
    int unk8;
    Value **blocks;
    void FUN_009EDA30(unsigned index);
};
struct FUN_009EDAA0_Type
{
    int pad0[0x11];
    Buffer buffer;
    unsigned Add(float a, float b, unsigned c);
};
// Appends a three-component value to a chunked buffer.

// From src/ThirdParty_Scaleform/0x009EC010_FUN_009EC010.cpp
// FUNCTION: 0x009EC010
bool Owner::FUN_009EC010(ArrayData *array, Dest *out, float scale)
{
    array->FUN_009E33E0(count);
    int n = colors ? colorCount : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *e = &chunks[i >> 6][i & 63];
        float y = e->y * scale;
        char *p = array->data + array->format->stride * i;
        Renderer *r = array->format->renderer;
        r->Set(p, scale * e->x, y, 0);
        int c = e->color;
        if (c == -1)
            r->SetOther(p, color);
        else
        {
            c &= 0xbfffffff;
            if (c >= n)
                r->SetColor(p, -1);
            else if (!colors[c].flag)
            {
                unsigned v = colors[c].value;
                unsigned char *b = (unsigned char *)&v;
                unsigned original = v;
                b[0] = (unsigned char)(original >> 16);
                b[2] = (unsigned char)original;
                r->SetColor(p, v);
            }
            r->SetOther(p, color | 0xff000000);
        }
    }
    Fill(array, out);
    return true;
}

// From src/ThirdParty_Scaleform/0x009ECBB0_FUN_009ECBB0.cpp
// FUNCTION: 0x009ECBB0
FUN_009ECBB0_State::FUN_009ECBB0_State()
{
    f[0] = 0.0f;
    f[1] = 0.0f;
    b[0] = false;
    f[2] = 0.0f;
    b[1] = false;
    f[3] = 0.0f;
    b[2] = false;
    f[4] = 0.0f;
    b[3] = false;
    f[5] = 0.0f;
    b[4] = false;
    f[6] = 0.0f;
    b[5] = false;
    f[7] = 0.0f;
    b[6] = false;
    f[8] = 0.0f;
    b[7] = false;
    f[9] = 0.0f;
    b[8] = false;
    f[10] = 0.0f;
    b[9] = false;
    f[11] = 0.0f;
    b[10] = false;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 0.0f;
    f[16] = 0.0f;
    f[17] = 0.0f;
    f[18] = 0.0f;
    f[19] = 0.0f;
    f[20] = 0.0f;
    f[21] = 0.0f;
    f[22] = 0.0f;
    f[23] = 0.0f;
    f[24] = 0.0f;
    f[25] = 0.0f;
    f[26] = 0.0f;
    f[27] = 0.0f;
    f[28] = 0.0f;
    f[29] = 0.0f;
    f[30] = 0.0f;
    f[31] = 0.0f;
    f[32] = 0.0f;
    f[33] = 0.0f;
    f[34] = 0.0f;
    f[35] = 0.0f;
    f[36] = 0.0f;
    f[37] = 0.0f;
    f[38] = 0.0f;
    f[39] = 0.0f;
    f[40] = 0.0f;
    f[41] = 0.0f;
    f[42] = 0.0f;
    f[43] = 0.0f;
    f[44] = 0.0f;
    f[45] = 0.0f;
    f[46] = 0.0f;
    f[47] = 0.0f;
    f[48] = 0.0f;
    f[49] = 0.0f;
    f[50] = 0.0f;
    f[51] = 0.0f;
}

// From src/ThirdParty_Scaleform/0x009EDA30_FUN_009EDA30.cpp
// FUNCTION: 0x009EDA30
void PageTable::FUN_009EDA30(unsigned int index)
{
    if (index >= capacity)
    {
        unsigned int newCap = growBy + capacity;
        void **newPages = (void **)GMemory::Alloc(newCap * sizeof(void *));
        if (pages)
        {
            memcpy(newPages, pages, count * 4);
            if (pages)
                GMemory::Free(pages);
        }
        capacity += growBy;
        pages = newPages;
    }
    pages[index] = GMemory::Alloc(0x300);
    count++;
}

// From src/ThirdParty_Scaleform/0x009EDAA0_FUN_009EDAA0.cpp
// FUNCTION: 0x009EDAA0
unsigned FUN_009EDAA0_Type::Add(float a, float b, unsigned c)
{
    Value v = {a, b, c};
    Buffer *s = &buffer;
    unsigned index = s->count >> 6;
    if (index >= s->capacity)
        s->FUN_009EDA30(index);
    s->blocks[index][s->count & 63] = v;
    ++s->count;
    return ((volatile Buffer *)s)->count - 1;
}
