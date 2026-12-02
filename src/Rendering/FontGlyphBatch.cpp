#include "GraphicsStructures/FontGlyphBatch.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"

template <> ECBase::ECDynArray<Renderer::VertexStreamEntry>::ECDynArray(unsigned int);
template <> void std::vector<Renderer::VertexStreamEntry>::push_back(const Renderer::VertexStreamEntry &);
template <> void std::vector<Renderer::VertexStreamEntry>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

// FUNCTION: 0x0055CAC0
GraphicsStructures::FontGlyphBatch::~FontGlyphBatch()
{
    if (vertexStorage != 0)
    {
        ::operator delete(vertexStorage);
        vertexStorage = 0;
    }
    Graphics::GraphicsDriver *submitDriver = Graphics::GetSubmitDriver();
    submitDriver->DestroyStream(vertexStream);
    if (batch != 0)
    {
        Graphics::GraphicsDriver *submitDriver = Graphics::GetSubmitDriver();
        submitDriver->DestroyBatch(batch);
        batch = 0;
    }
    driver = 0;
}

// FUNCTION: 0x0055CB60
void GraphicsStructures::FontGlyphBatch::LockVertexBuffer()
{
    vertexCount = 0;
    D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *currentDriver = manager->GetCurrentDriver();
    lockedVertices = static_cast<Vertex *>(currentDriver->LockBuffer(vertexStream, 0, 0, 1));
}

// FUNCTION: 0x0055CBA0
void GraphicsStructures::FontGlyphBatch::UnlockVertexBuffer()
{
    D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *currentDriver = manager->GetCurrentDriver();
    currentDriver->UnlockBuffer(vertexStream);
}

// FUNCTION: 0x0055CBF0
void GraphicsStructures::FontGlyphBatch::SetGlyphRects(float *rects)
{
    unsigned int counter = 0;
    int o = 0;
    do
    {
        int j = 0;
        do
        {
            glyphRects[o][j] = rects[static_cast<unsigned short>(counter++)];
            j++;
        } while (j < 4);
        o++;
    } while (o < 0x80);
}

// FUNCTION: 0x0055CC30
void GraphicsStructures::FontGlyphBatch::SetLeftOffset(unsigned int offset)
{
    leftOffset = offset;
}

// FUNCTION: 0x0055CC40
bool GraphicsStructures::FontGlyphBatch::AddText(const ECBase::ECString &text, int x, int y, const float *color)
{
    if (vertexCount + text.size() * 6 >= 0x6000)
        return false;
    if (text.size() == 0)
        return false;

    float penY = (float)y;
    unsigned packed = driver->PackColor(color);
    float penX = (float)x - leftOffset;
    const float startX = penX;
    unsigned triangles = 0;
    const wchar_t *cursor = text.c_str();
    Vertex *out = lockedVertices + vertexCount;
    if (*cursor)
    {
        unsigned vertices = 0;
        do
        {
            wchar_t ch = *cursor++;
            if (ch == L'\n')
            {
                penX = startX;
                penY += (glyphRects[32][3] - glyphRects[32][1]) * atlasHeight;
            }
            if ((ch - 32) < 0 || (ch - 32) >= 96)
                continue;

            float u1 = glyphRects[ch][0], v1 = glyphRects[ch][1];
            float u2 = glyphRects[ch][2], v2 = glyphRects[ch][3];
            float width = (u2 - u1) * atlasWidth;
            float height = (v2 - v1) * atlasHeight;
            if (ch != L' ')
            {
                out->Set((float)(penX + 0.0 - 0.5), (float)(penY + height - 0.5), u1, v2, packed);
                ++out;
                out->Set((float)(penX + 0.0 - 0.5), (float)(penY + 0.0 - 0.5), u1, v1, packed);
                ++out;
                out->Set((float)(penX + width - 0.5), (float)(penY + height - 0.5), u2, v2, packed);
                ++out;
                out->Set((float)(penX + width - 0.5), (float)(penY + 0.0 - 0.5), u2, v1, packed);
                ++out;
                out->Set((float)(penX + width - 0.5), (float)(penY + height - 0.5), u2, v2, packed);
                ++out;
                out->Set((float)(penX + 0.0 - 0.5), (float)(penY + 0.0 - 0.5), u1, v1, packed);
                ++out;
                triangles += 2;
                vertices += 6;
                if (vertices > 0x5ffa)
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
                                                   int a, int b, int c)
    : name(name)
{
    this->driver = driver;
    unk83C = a;
    unk840 = b;
    unk1C = c;
    leftOffset = 0;
    void *buf = ::operator new(0xc0000);
    atlasHeight = 0x200;
    atlasWidth = 0x200;
    vertexStorage = buf;
    vertexStream = 0;
    batch = 0;
    vertexCount = 0;
    unk848 = 0x14;
    vertexStream = this->driver->CreateVertexStream(buf, 0xc0000, 3, 1, 0, 0);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    Renderer::VertexStreamEntry entry;
    entry.stream = vertexStream;
    entry.offset = 0;
    entry.unk8 = 0;
    entry.stride = 0x20;
    streams.push_back(entry);
    VertexElement elems[4];
    elems[3].stream = -1;
    elems[0].stream = 0;
    elems[0].offset = 0;
    elems[0].type = 3;
    elems[0].usage = 9;
    elems[0].usageIndex = 0;
    elems[0].method = 0;
    elems[1].stream = 0;
    elems[1].offset = 0x10;
    elems[1].type = 4;
    elems[1].usage = 0xa;
    elems[1].usageIndex = 0;
    elems[1].method = 0;
    elems[2].stream = 0;
    elems[2].offset = 0x14;
    elems[2].type = 1;
    elems[2].usage = 5;
    elems[2].usageIndex = 0;
    elems[2].method = 0;
    // The driver interface declares the vertex-element argument as a 32-bit word.
    batch = this->driver->CreateBatchWithPrimitive(&streams, 0x6000, 0, 0, 0, reinterpret_cast<int>(elems), 0);
}

// FUNCTION: 0x0055CBD0
Graphics::Batch *GraphicsStructures::FontGlyphBatch::GetBatch() const
{
    return batch;
}

// FUNCTION: 0x0055CBE0
unsigned int GraphicsStructures::FontGlyphBatch::GetLineHeight() const
{
    return unk848;
}
