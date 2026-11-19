
namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class FontGlyphBatch;

extern wchar_t* DAT_00C3190C;
extern unsigned DAT_00C31920;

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
    Font(void* device, int sizeA, int sizeB);
    virtual void SetGlyphRects();
    virtual void SetLeftOffset();
    virtual bool SetSizeA(int value);
    virtual ~Font();
    virtual void DrawText();
    virtual void LockVertexBuffer();
    virtual void Flush();
    void DrawText(void* text, int x, int y, unsigned int colour);
    void CreateMaterialInstance(void* materialName);
    void LoadDefinition();
    static int s_defaultMaterialName[7];
private:
    FontGlyphBatch* glyphBatch;
    void* owner;
    char pad0[0x80C - 0x0C];
    int sizeA;
    int sizeB;
    void* material;
};
}

// FUNCTION: 0x0053C770
GraphicsStructures::Font::Font(void* device, int sizeA_, int sizeB_)
{
    owner = device;
    sizeA = sizeA_;
    sizeB = sizeB_;
    material = 0;
    wchar_t* s = DAT_00C3190C;
    if (DAT_00C31920 < 8) {
        s = (wchar_t*)&DAT_00C3190C;
    }
    {
        std::wstring name(s);
        typedef void* (__thiscall *CreateBatchFn)(void* self, void* name, int a, int b, int flags);
        CreateBatchFn fn = (CreateBatchFn)((*(void***)owner)[0xe4 / 4]);
        glyphBatch = (FontGlyphBatch*)fn(owner, &name, sizeA, sizeB, 0);
    }
    CreateMaterialInstance(s_defaultMaterialName);
    LoadDefinition();
}
