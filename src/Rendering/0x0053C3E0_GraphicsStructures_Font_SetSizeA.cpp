// Candidate for 0x0053C3E0 GraphicsStructures::Font::SetSizeA.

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
    virtual bool SetSizeA(int value);
    virtual ~Font();
    virtual void DrawText();
    virtual void LockVertexBuffer();
    virtual void Flush();
    void *glyphBatch;
    void *owner;
    char pad0[0x80C - 0x0C];
    int sizeA;
    int sizeB;
    void *material;
};
}

// FUNCTION: 0x0053C3E0
bool GraphicsStructures::Font::SetSizeA(int value)
{
    if (0 < value) {
        sizeA = value;
        return true;
    }
    return false;
}
