// Candidate for 0x0053C3D0 GraphicsStructures::Font::LockVertexBuffer. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class FontGlyphBatch {
public:
    void LockVertexBuffer();  // 0x0055CB60, plain ret, no stack args
};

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
    virtual void SetLeftOffset();
    virtual void SetSizeA();
    virtual ~Font();
    virtual void DrawText();
    virtual void LockVertexBuffer();
    virtual void Flush();
    FontGlyphBatch* glyphBatch;  // +0x4
    void* owner;                 // +0x8
    char pad0[0x808 - 0x0C];
    int sizeA;                   // +0x80C
    int sizeB;                   // +0x810
    void* material;              // +0x814
};
}

// FUNCTION: 0x0053C3D0
void GraphicsStructures::Font::LockVertexBuffer() {
    glyphBatch->LockVertexBuffer();
}
