#pragma once

#include "ECBase/ECString.h"
#include "Math/Vector4f.h"
#include <stddef.h>

namespace Graphics
{
class Batch;
class GraphicsDriver;
class VertexRenderStream;
} // namespace Graphics

namespace GraphicsStructures
{

class FontGlyphBatch
{
  public:
    ~FontGlyphBatch();                       // 0x0055CAC0
    unsigned int GetLineHeight() const;      // 0x0055CBE0 (folded getter at +0x848)
    unsigned int GetVertexCount() const;     // 0x004ECF70 (folded getter at +0x2C)
    Graphics::Batch *GetBatch() const;       // 0x0055CBD0 (folded getter at +0x28)
    void LockVertexBuffer();                 // 0x0055CB60
    void UnlockVertexBuffer();               // 0x0055CBA0
    void SetGlyphRects(float *rects);        // 0x0055CBF0
    void SetLeftOffset(unsigned int offset); // 0x0055CC30
    bool AddText(const ECBase::ECString &text, int x, int y,
                 const float *color);                                                                    // 0x0055CC40
    FontGlyphBatch(const ECBase::ECString &name, Graphics::GraphicsDriver *driver, int a, int b, int c); // 0x0055D090

    struct Vertex
    {
        Math::Vector4f position;
        unsigned int color;
        float u, v;

        __forceinline void Set(float x, float y, float u, float v, unsigned int color)
        {
            position = Math::Vector4f(x, y, 0.9f, 1.0f);
            this->color = color;
            this->u = u;
            this->v = v;
        }
    };

    ECBase::ECString name;                      // +0x0
    int unk1C;                                  // +0x1C
    void *vertexStorage;                        // +0x20
    Graphics::VertexRenderStream *vertexStream; // +0x24
    Graphics::Batch *batch;                     // +0x28
    unsigned int vertexCount;                   // +0x2C
    unsigned int atlasWidth;                    // +0x30
    unsigned int atlasHeight;                   // +0x34
    float glyphRects[128][4];                   // +0x38
    unsigned int leftOffset;                    // +0x838
    int unk83C;                                 // +0x83C
    int unk840;                                 // +0x840
    Graphics::GraphicsDriver *driver;           // +0x844
    int unk848;                                 // +0x848
    Vertex *lockedVertices;                     // +0x84C
};

typedef char FontGlyphBatch_vertex_size[sizeof(FontGlyphBatch::Vertex) == 0x20 ? 1 : -1];
typedef char FontGlyphBatch_off_glyphRects[offsetof(FontGlyphBatch, glyphRects) == 0x38 ? 1 : -1];
typedef char FontGlyphBatch_off_lockedVertices[offsetof(FontGlyphBatch, lockedVertices) == 0x84C ? 1 : -1];
typedef char FontGlyphBatch_size[sizeof(FontGlyphBatch) == 0x850 ? 1 : -1];

} // namespace GraphicsStructures
