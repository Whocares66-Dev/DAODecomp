#include <intrin.h>
#include <xmmintrin.h>
#include "Math/VectorUA4f.h"
#include "Gff4/TemplateView.h"

typedef __m128 Vec4A;
struct Raw28 { int buf[4]; };
__declspec(align(16)) struct Def5 { float v[5]; };

namespace Math {
struct Vector4f { float x, y, z, w;
    Vector4f() {}
    __forceinline Vector4f& operator=(const Vector4f& o) { x=o.x; y=o.y; z=o.z; w=o.w; return *this; }
};

}

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring substr(unsigned int pos, unsigned int count) const;
    wchar_t buf[10];
    unsigned int unk14;
    int pad2;
    __forceinline unsigned int size() const { return unk14; }
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K& key);
    int pad[0x54 / 4];
};
}

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(const wchar_t* s);
    void Assign(const wchar_t* s);
    int buf[7];
};
}

namespace Gff4 {
class StructReader {
public:
    TemplateView GetTemplateView();
    void* ReadFloatVector3(void* out, const void* field, const float* def);
    void* ReadFloatVector4ById(void* out, unsigned int id, const void* def);
    void* ReadFloatVector4(void* out, const void* field, const void* def);
    void* ReadList(const void* field, void* out);
    const wchar_t* ReadStringPtr(const void* field, void* def);
    float ReadFloat(const void* field, float* def);
    unsigned char ReadByte(const void* field, unsigned char* def);
    int pad[4];
};
class ListReader {
public:
    StructReader GetStructElement(unsigned int index);
    __forceinline unsigned& GetCount(unsigned& n) const { if(dataPtr) n=*(unsigned*)dataPtr; else n=0; return n; }
    void* dataPtr;
    int pad[3];
};
}

namespace EC {
class ModelPlacement {
public:
    void ReadLightmapAtlases(Gff4::StructReader* reader);
    Vec4A pos;                                              // 0x00
    Math::Vector4f vec10;                                   // 0x10
    float f20;                                              // 0x20
    ECBase::ECString str24;                                 // 0x24
    ECBase::ECString str40;                                 // 0x40
    stdext::hash_map<std::wstring, Math::Vector4f> colors;  // 0x5c
    std::wstring name;                                      // 0xb0
    int pad_cc[0x70 / 4];                                   // 0xcc
    unsigned char b13c;                                     // 0x13c
    unsigned char b13d;                                     // 0x13d
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace EC {
// FUNCTION: 0x00A29A80
void __stdcall ReadModelPlacement(Gff4::StructReader* reader, ModelPlacement* record)
{
    ModelPlacement* rec = record;
    Gff4::StructReader* rd = reader;
    struct __declspec(align(16)) { float x,y,z,w; } defaults;
    const wchar_t* stringDefault;
    struct __declspec(align(16)) Aligned4 { float x,y,z,w; };
    Aligned4 v80;

    bool bVar8 = false;
    unsigned char uVar2 = 0;

    defaults.x = 0.0f; defaults.y = 0.0f; defaults.z = 0.0f;

    void* tv;
    void* fld;
    rd->ReadFloatVector3(&v80, rd->GetTemplateView().FindFieldById(4), &defaults.x);
    defaults.x = 0.0f; defaults.y = 0.0f; defaults.z = 0.0f; defaults.w = 1.0f;
    rec->pos = *(Vec4A*)&v80;

    Math::Vector4f* q = (Math::Vector4f*)rd->ReadFloatVector4ById(&Math::Vector4f(), 5, &defaults.x);
    rec->vec10 = *q;

    rec->b13d = (rec->name.size() > 4 && ((ECBase::ECString*)&rec->name.substr(0, 4))->EqualsNoCase(L"prp_")) ? 1 : 0;

    rec->f20 = 1.0f;
    fld = rd->GetTemplateView().FindFieldById(0xbf3);
    if (fld != 0) {
        float d8 = 0.0f;
        fld = rd->GetTemplateView().FindFieldById(0xbf3);
        rec->f20 = rd->ReadFloat(fld, &d8);
    }

    fld = rd->GetTemplateView().FindFieldById(0xdb0);
    if (fld != 0) {
        const wchar_t* def = 0;
        fld = rd->GetTemplateView().FindFieldById(0xdb0);
        const wchar_t* s = rd->ReadStringPtr(fld, &def);
        rec->str24.Assign(s);
    }

    fld = rd->GetTemplateView().FindFieldById(0xdb1);
    if (fld != 0) {
        const wchar_t* def = 0;
        fld = rd->GetTemplateView().FindFieldById(0xdb1);
        const wchar_t* s = rd->ReadStringPtr(fld, &def);
        rec->str40.Assign(s);
    }

    fld = rd->GetTemplateView().FindFieldById(0xc25);
    if (fld != 0) {
        unsigned char d1 = 0;
        fld = rd->GetTemplateView().FindFieldById(0xc25);
        rec->b13c = rd->ReadByte(fld, &d1);
    }

    fld = rd->GetTemplateView().FindFieldById(0xdb2);
    Gff4::ListReader list;
    rd->ReadList(&list, fld);
    unsigned int count;
    list.GetCount(count);
    _ReadWriteBarrier();

    unsigned int i = 0;
    if (i < count) {
        defaults.x = 0.0f; defaults.y = 0.0f; defaults.z = 0.0f; defaults.w = 1.0f; stringDefault = 0;
        do {
            Gff4::StructReader elem = list.GetStructElement(i);
            fld = elem.GetTemplateView().FindFieldById(0xdb3);
            const wchar_t* ps = elem.ReadStringPtr(fld, &stringDefault);
            {
            std::wstring key(ps);
            Aligned4 value;
            elem.ReadFloatVector4(&value, elem.GetTemplateView().FindFieldById(0xdb4), &defaults.x);
            Math::VectorUA4f src((const void*)&value);
            ((Math::VectorUA4f*)&rec->colors[key])->Math::VectorUA4f::VectorUA4f((const void*)&src);
            }
            ++i;
        } while (i < count);
    }

    rec->ReadLightmapAtlases(rd);
}
}
