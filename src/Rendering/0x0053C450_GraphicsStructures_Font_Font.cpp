namespace Graphics {

class MaterialObjectRef {
public:
    virtual void Slot0(int flags);
};

void* GetSubmitDriver();

class IFont {
public:
    virtual ~IFont() {}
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
    void* glyphBatch;
    void* owner;
    char pad0[0x80C - 0x0C];
    int sizeA;
    int sizeB;
    void* material;
};

}

// FUNCTION: 0x0053C450
GraphicsStructures::Font::~Font()
{
    int zero = 0;
    void* drv = Graphics::GetSubmitDriver();
    ((void (__thiscall*)(void*, void*))(*(int**)drv)[0xe8 / 4])(drv, glyphBatch);
    void* mat = material;
    glyphBatch = (void*)zero;
    if (mat != (void*)zero) {
        reinterpret_cast<Graphics::MaterialObjectRef*>(mat)->Slot0(1);
    }
    material = (void*)zero;
}
