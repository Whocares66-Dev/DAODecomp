// Candidate for 0x0053C400 GraphicsStructures::Font::SetGlyphRects. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    void SetGlyphRects(float *rects);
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
    virtual void SetGlyphRects(float *rects);
    virtual void SetLeftOffset();
    virtual void SetSizeA();
    virtual ~Font();
    virtual void DrawText();
    virtual void LockVertexBuffer();
    virtual void Flush();
    FontGlyphBatch *glyphBatch;
    void *owner;
    int pad0[0x800 / 4];
    int sizeA;
    int sizeB;
    void *material;
};
}

// FUNCTION: 0x0053C400
void GraphicsStructures::Font::SetGlyphRects(float *rects)
{
    glyphBatch->SetGlyphRects(rects);
}
