#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class G2DA {
public:
    unsigned int GetColumnCount();
};

class DataObj {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(unsigned int n);
};

class FontGlyphBatch : public G2DA {
public:
    void UnlockVertexBuffer();
    DataObj* GetDword_0x28();
};

class MaterialObjectRef {
public:
    virtual void Slot0(int flags);
    virtual void Slot1();
    virtual void Slot2(void* a, void* ctx, int c);
    bool SelectSemantic(void* name);
};

namespace Graphics {
class IFont {
public:
    virtual ~IFont();
    virtual void DrawText() = 0;
    virtual void LockVertexBuffer() = 0;
    virtual void Flush(void* context) = 0;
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
    virtual void Flush(void* context);
private:
    FontGlyphBatch* glyphBatch;
    void* owner;
    char pad0[0x814 - 0x0C];
    MaterialObjectRef* material;
};
}

// FUNCTION: 0x0053C4D0
void GraphicsStructures::Font::Flush(void* context)
{
    glyphBatch->UnlockVertexBuffer();
    if (glyphBatch->GetColumnCount() != 0) {
        static std::wstring s_defaultSemantic(L"Default");
        material->SelectSemantic(&s_defaultSemantic);
        glyphBatch->GetDword_0x28()->Slot2(glyphBatch->GetColumnCount());
        material->Slot2(glyphBatch->GetDword_0x28(), context, 1);
    }
}
