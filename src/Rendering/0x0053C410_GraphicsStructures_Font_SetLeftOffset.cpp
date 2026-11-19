// Candidate for 0x0053C410 GraphicsStructures::Font::SetLeftOffset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    void SetLeftOffset(unsigned int offset);
};
}

namespace Graphics {
class IFont {
public:
    virtual ~IFont();
    virtual void DrawText() = 0;
    virtual void LockVertexBuffer() = 0;
    virtual void Flush() = 0;
};
}

namespace GraphicsStructures {
class Font : public Graphics::IFont {
public:
    virtual void SetGlyphRects();
    virtual void SetLeftOffset(int offset);
    virtual void SetSizeA();
    virtual ~Font();
    virtual void DrawText();
    virtual void LockVertexBuffer();
    virtual void Flush();
    FontGlyphBatch* glyphBatch;
    void* owner;
    char pad0[0x80C - 0x08];
    int sizeA;
    int sizeB;
    void* material;
};
}

// FUNCTION: 0x0053C410
void GraphicsStructures::Font::SetLeftOffset(int offset)
{
    glyphBatch->SetLeftOffset(offset);
}
