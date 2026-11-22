#include "Gff4/TemplateView.h"
#include "Math/VectorUA4f.h"
#include "Renderer/FBFloat32Resource.h"
namespace Renderer { class FrameBufferEffect; }
// Candidate for 0x00457DF0 Renderer::LoadFBEffectFromGFF. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int proxy;
    char storage[16];
    unsigned int size;
    int capacity;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline T& At(unsigned int i) { unsigned int n = first ? (unsigned int)(last-first) : 0; if (i < n) return first[i]; return s_default; }
    static T s_default;
    __forceinline T& operator[](unsigned int i) { if (!first || i >= (unsigned int)(last-first)) return s_default; return first[i]; }
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString() : std::wstring() {}
    ECString(const wchar_t* s) : std::wstring(s) {}
    bool EqualsNoCase(const ECString& other) const;
    void Assign(const wchar_t* s);
};
template<class T>
class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n) : std::vector<T>(n) {}
    void RemoveAt(unsigned int index);
    void DeleteAll(bool deleteElements);
};
}

namespace Gff4 {
class ImageView;
struct __declspec(align(16)) Vector4 {
    float x, y, z, w;
    Vector4(const Vector4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    __forceinline operator const Math::VectorUA4f&() const { return *(const Math::VectorUA4f*)this; }
};
class ValueRef {
public:
    ValueRef() {}
    ValueRef(unsigned int n, ImageView* p, unsigned int o, unsigned int t) : image(p), imageSize(n), offset(o), typeWord(t) {}
    ImageView* image;
    unsigned int imageSize;
    unsigned int offset;
    unsigned int typeWord;
    float ReadFloat();
    Vector4 ReadVector4();
};

class StructReader;
class ListReader {
public:
    void* dataPtr;
    int pad[3];
    StructReader GetStructElement(unsigned int index);
};

class StructReader {
public:
    ImageView* image;
    unsigned int imageSize;
    unsigned int typeIndex;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    wchar_t* ReadStringPtr(void* field, unsigned int* defaultValue);
    ListReader ReadList(void* field);
    unsigned int GetFieldRawDword(void* field);
    unsigned int* GetFieldTypeWord(unsigned int* out, void* field);
};
}

namespace Renderer {
    class FrameBufferEffect {
    public:
        int pad0[2];
        ECBase::ECString name;
        __forceinline ECBase::ECString& GetName() { return name; }
        FBFloat32Resource* FindResource(std::wstring* name);
    };

    int __cdecl LoadFrameBufferEffects(void* fileName, void* effectsOut);
    FrameBufferEffect* __cdecl LoadFBEffectFromGFF(Gff4::StructReader* reader);
}

// FUNCTION: 0x00457DF0
Renderer::FrameBufferEffect* __cdecl Renderer::LoadFBEffectFromGFF(Gff4::StructReader* reader)
{
    Renderer::FrameBufferEffect* local120 = 0;
    unsigned int local124 = 0;
    unsigned int local108;
    unsigned int local_e4;
    unsigned int local_e8;
    Gff4::ValueRef local_f4;
    __declspec(align(16)) float local_d0[4];
    Gff4::TemplateView local_c0;
    float local_b0[6];
    Gff4::TemplateView local_98;
    Gff4::TemplateView local_88;

    void* field0 = ((Gff4::TemplateView*)reader->GetTemplateView(&local_98))->FindFieldById(0x1590);
    wchar_t* s0 = reader->ReadStringPtr(field0, &local124);
    ECBase::ECString local40(s0);
    local124 = 0;
    void* field1 = ((Gff4::TemplateView*)reader->GetTemplateView(local_d0))->FindFieldById(0x1591);
    wchar_t* s1 = reader->ReadStringPtr(field1, &local124);
    ECBase::ECString local5c(s1);

    if (local40.size != 0 && local5c.size != 0) {
        ECBase::ECDynArray<Renderer::FrameBufferEffect*> local118(0);
        if (Renderer::LoadFrameBufferEffects(&local40, &local118) != 0) {
            unsigned int count = local118.first == 0 ? 0 : (local118.last - local118.first);
            unsigned int i = 0;
            if (count > 0) {
                for (; i < count; i = i + 1) {
                    if (local5c.EqualsNoCase(local118[i]->GetName()) == true) {
                        local120 = local118.At(i);
                        local118.RemoveAt(i);
                        break;
                    }
                }
            }
            local118.DeleteAll(false);
            if (local120 != 0) {
                ECBase::ECString local78;
                void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&local_f4))->FindFieldById(0x1592);
                Gff4::ListReader local_e0 = reader->ReadList(field);
                unsigned int nelem = local_e0.dataPtr != 0 ? *(unsigned int*)local_e0.dataPtr : 0;
                local124 = 0;
                if (nelem > 0) {
                    local108 = 0;
                    do {
                        Gff4::StructReader local_104 = local_e0.GetStructElement(local124);
                        field = ((Gff4::TemplateView*)local_104.GetTemplateView(&local_88))->FindFieldById(0x1593);
                        wchar_t* s = local_104.ReadStringPtr(field, &local108);
                        local78.Assign(s);
                        Renderer::FBFloat32Resource* r = (Renderer::FBFloat32Resource*)local120->FindResource(&local78);
                        if (r != 0) {
                            field = ((Gff4::TemplateView*)local_104.GetTemplateView(&local_c0))->FindFieldById(0x1594);
                            unsigned int* tw = local_104.GetFieldTypeWord(&local_e4, field);
                            local_e8 = *tw;
                            unsigned int raw = local_104.GetFieldRawDword(field);
                            Gff4::ImageView* image = local_104.image;
                            unsigned int imageSize = local_104.imageSize;
                            local_f4.offset = raw;
                            int kind = r->kind;
                            local_f4.image = image;
                            local_f4.imageSize = imageSize;
                            local_f4.typeWord = local_e8;
                            switch (kind) {
                            case 3: {
                                r->SetValue(local_f4.ReadFloat());
                            break; }
                            case 4: {
                                ((Math::VectorUA4f*)local_d0)->Math::VectorUA4f::VectorUA4f(local_f4.ReadVector4());
                                ((Math::VectorUA4f*)((char*)r + 0x2c))->Math::VectorUA4f::VectorUA4f((const void*)local_d0);
                                break; }
                            }
                        }
                        local124 = local124 + 1;
                    } while (local124 < nelem);
                }
            }
        }

    }
    return local120;
}

