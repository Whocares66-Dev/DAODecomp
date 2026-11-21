#pragma once

namespace std {
class wstring {
public:
    int allocator; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned int size; unsigned int capacity;
    wstring(const wchar_t*); wstring(const wstring&); ~wstring(); void append(const wchar_t*);
};
}
class G2DA { public: unsigned int GetColumnCount(); };
class DataObj { public: virtual void Slot0(); virtual void Slot1(); virtual void Slot2(unsigned int); };
class FontGlyphBatch : public G2DA { public: void LockVertexBuffer(); void UnlockVertexBuffer(); DataObj* GetDword_0x28(); };
namespace Graphics {
class MaterialObjectRef {
public:
    virtual void Slot0(int flags); virtual void Slot1(); virtual void Slot2(void*, void*, int);
    bool SelectSemantic(void*); bool IsValid() const;
};
class IFont {
public:
    virtual ~IFont() {}
    virtual void DrawText(void*, int, int, unsigned int) = 0;
    virtual void LockVertexBuffer() = 0;
    virtual void Flush(void*) = 0;
};
}
namespace GraphicsStructures {
class FontGlyphBatch : public ::FontGlyphBatch {
public:
    void SetGlyphRects(float*); void SetLeftOffset(unsigned int); bool AddText(void*, int, int, unsigned int);
};
class Font : public Graphics::IFont {
public:
    Font(void*, int, int);
    virtual ~Font();
    virtual void DrawText(void*, int, int, unsigned int);
    virtual void LockVertexBuffer();
    virtual void Flush(void*);
    virtual void SetGlyphRects(float*);
    virtual void SetLeftOffset(int);
    virtual bool SetSizeA(int);
    void CreateMaterialInstance(void*);
    void LoadDefinition();
    static int s_defaultSemanticName[7];
    static int s_defaultMaterialName[7];
    static std::wstring s_defaultDefinitionName;
private:
    FontGlyphBatch* glyphBatch;
    void* owner;
    char pad0[0x80C - 0x0C];
    int sizeA;
    int sizeB;
    Graphics::MaterialObjectRef* material;
};
}








