#include "PCH/GraphicsPCH.h"
#include "Graphics/PrimitiveType.h"
#include "GraphicsStructures/FontGlyphBatch.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/LockFlags.h"
#include "Graphics/ResourceUsage.h"
#include "Graphics/VertexRenderStream.h"
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include <d3d9.h>
#include <stddef.h>

namespace
{
const unsigned VerticesPerGlyph = 6;
const unsigned VertexCapacity = 4096 * VerticesPerGlyph;

// D3D9 pretransformed vertices use a half-pixel offset.
inline float GlyphPosition(float origin, float offset = 0.0f)
{
    return origin + offset - 0.5;
}

} // namespace

// FUNCTION: 0x0055CAC0
GraphicsStructures::FontGlyphBatch::~FontGlyphBatch()
{
    if (vertexStorage != 0)
    {
        ::operator delete(vertexStorage);
        vertexStorage = 0;
    }
    Graphics::GetSubmitDriver()->DestroyStream(vertexStream);
    if (batch != 0)
    {
        Graphics::GetSubmitDriver()->DestroyBatch(batch);
        batch = 0;
    }
    driver = 0;
}

// FUNCTION: 0x0055CB60
void GraphicsStructures::FontGlyphBatch::LockVertexBuffer()
{
    vertexCount = 0;
    Graphics::GraphicsDriver *currentDriver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    lockedVertices = static_cast<Vertex *>(currentDriver->LockBuffer(vertexStream, 0, 0, Graphics::LockDiscard));
}

// FUNCTION: 0x0055CBA0
void GraphicsStructures::FontGlyphBatch::UnlockVertexBuffer()
{
    Graphics::GraphicsDriver *currentDriver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    currentDriver->UnlockBuffer(vertexStream);
}

// FUNCTION: 0x0055CBD0
Graphics::Batch *GraphicsStructures::FontGlyphBatch::GetBatch() const
{
    return batch;
}

// FUNCTION: 0x0055CBE0
unsigned int GraphicsStructures::FontGlyphBatch::GetLineHeight() const
{
    return lineHeight;
}

// FUNCTION: 0x0055CBF0
void GraphicsStructures::FontGlyphBatch::SetGlyphRects(float *rects)
{
    unsigned short index = 0;
    for (unsigned glyph = 0; glyph < _countof(glyphRects); ++glyph)
    {
        unsigned i = 0;
        do
        {
            glyphRects[glyph][i] = rects[index++];
            ++i;
        } while (i < _countof(glyphRects[glyph]));
    }
}

// FUNCTION: 0x0055CC30
void GraphicsStructures::FontGlyphBatch::SetLeftOffset(unsigned int offset)
{
    leftOffset = offset;
}

// FUNCTION: 0x0055CC40
bool GraphicsStructures::FontGlyphBatch::AddText(const ECBase::ECString &text, int x, int y, const float *color)
{
    if (vertexCount + text.size() * VerticesPerGlyph >= VertexCapacity)
        return false;
    if (text.empty())
        return false;

    float penY = y;
    const unsigned packed = driver->PackColor(color);
    float penX = x;
    penX -= leftOffset;
    const float startX = penX;
    unsigned triangles = 0;
    const wchar_t *cursor = text.c_str();
    Vertex *out = lockedVertices + vertexCount;
    if (*cursor)
    {
        unsigned vertices = 0;
        do
        {
            const wchar_t ch = *cursor++;
            if (ch == L'\n')
            {
                penX = startX;
                penY += (glyphRects[L' '][3] - glyphRects[L' '][1]) * atlasHeight;
            }
            if ((ch - L' ') < 0 || (ch - L' ') >= 96)
                continue;

            const float u1 = glyphRects[ch][0], v1 = glyphRects[ch][1];
            const float u2 = glyphRects[ch][2], v2 = glyphRects[ch][3];
            const float width = (u2 - u1) * atlasWidth;
            const float height = (v2 - v1) * atlasHeight;
            if (ch != L' ')
            {
                out->Set(GlyphPosition(penX), GlyphPosition(penY, height), u1, v2, packed);
                ++out;
                out->Set(GlyphPosition(penX), GlyphPosition(penY), u1, v1, packed);
                ++out;
                out->Set(GlyphPosition(penX, width), GlyphPosition(penY, height), u2, v2, packed);
                ++out;
                out->Set(GlyphPosition(penX, width), GlyphPosition(penY), u2, v1, packed);
                ++out;
                out->Set(GlyphPosition(penX, width), GlyphPosition(penY, height), u2, v2, packed);
                ++out;
                out->Set(GlyphPosition(penX), GlyphPosition(penY), u1, v1, packed);
                ++out;
                triangles += 2;
                vertices += VerticesPerGlyph;
                if (vertices > VertexCapacity - VerticesPerGlyph)
                    break;
            }
            penX += width - (2 * leftOffset);
        } while (*cursor);
    }
    vertexCount += triangles * 3;
    return true;
}

// FUNCTION: 0x0055D090
GraphicsStructures::FontGlyphBatch::FontGlyphBatch(const ECBase::ECString &name, Graphics::GraphicsDriver *driver,
                                                   int height, int width, int flags)
    : name(name)
{
    this->driver = driver;
    viewportHeight = height;
    viewportWidth = width;
    unk1C = flags;
    leftOffset = 0;
    const unsigned bufferBytes = VertexCapacity * sizeof(Vertex);
    vertexStorage = ::operator new(bufferBytes);
    atlasHeight = 512;
    atlasWidth = 512;
    vertexStream = 0;
    batch = 0;
    vertexCount = 0;
    lineHeight = 20;
    vertexStream = this->driver->CreateVertexStream(vertexStorage, bufferBytes,
                                                    Graphics::UsageDynamic | Graphics::UsageWriteOnly, 1, false, false);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    Renderer::VertexStreamEntry entry;
    entry.stream = vertexStream;
    entry.number = 0;
    entry.byteOffset = 0;
    entry.stride = sizeof(Vertex);
    streams.push_back(entry);
    VertexElement elems[4];
    elems[3].stream = -1;
    elems[0].stream = 0;
    elems[0].offset = offsetof(Vertex, position);
    elems[0].type = D3DDECLTYPE_FLOAT4;
    elems[0].usage = D3DDECLUSAGE_POSITIONT;
    elems[0].usageIndex = 0;
    elems[0].method = D3DDECLMETHOD_DEFAULT;
    elems[1].stream = 0;
    elems[1].offset = offsetof(Vertex, color);
    elems[1].type = D3DDECLTYPE_D3DCOLOR;
    elems[1].usage = D3DDECLUSAGE_COLOR;
    elems[1].usageIndex = 0;
    elems[1].method = D3DDECLMETHOD_DEFAULT;
    elems[2].stream = 0;
    elems[2].offset = offsetof(Vertex, u);
    elems[2].type = D3DDECLTYPE_FLOAT2;
    elems[2].usage = D3DDECLUSAGE_TEXCOORD;
    elems[2].usageIndex = 0;
    elems[2].method = D3DDECLMETHOD_DEFAULT;
    batch = this->driver->CreateBatchWithPrimitive(&streams, VertexCapacity, Graphics::PrimitiveTriangleList, 0, 0,
                                                   elems, 0);
}

// folded in the exe with G2DA::GetColumnCount (0x004ECF70)
unsigned int GraphicsStructures::FontGlyphBatch::GetVertexCount() const
{
    return vertexCount;
}
