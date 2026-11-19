namespace Graphics {

class MaterialObjectRef {
public:
    bool IsValid() const;
};

class IFont {
public:
    virtual ~IFont();
    virtual void DrawText() = 0;
    virtual void LockVertexBuffer() = 0;
    virtual void Flush() = 0;
};

}

namespace GraphicsStructures {

class FontGlyphBatch {
public:
    bool AddText(void* text, int x, int y, unsigned int color);
};

class Font : public Graphics::IFont {
public:
    virtual void SetGlyphRects();
    virtual void SetLeftOffset();
    virtual bool SetSizeA(int value);
    virtual ~Font();
    virtual void DrawText();
    virtual void LockVertexBuffer();
    virtual void Flush();
    void CreateMaterialInstance(void* materialName);
    void DrawText(void* text, int x, int y, unsigned int colour);
    static int s_defaultMaterialName[7];
private:
    FontGlyphBatch* glyphBatch;
    void* owner;
    char pad0[0x80C - 0x0C];
    int sizeA;
    int sizeB;
    Graphics::MaterialObjectRef* material;
};

}

// FUNCTION: 0x0053C710
void GraphicsStructures::Font::DrawText(void* text, int x, int y, unsigned int colour)
{
    static int s_drawEnabled;
    if (material != 0) {
        if (!material->IsValid()) {
            CreateMaterialInstance(s_defaultMaterialName);
        }
        if (*(int*)((char*)text + 0x14) != 0 && s_drawEnabled != 0) {
            glyphBatch->AddText(text, x, y, colour);
        }
    }
}
