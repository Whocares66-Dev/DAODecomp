#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include <xmmintrin.h>
#include "Math/VectorUA4f.h"
#include "Gff4/TemplateView.h"
// Preserve the game's out-of-line wide-string operations alongside the
// VC8 basic_string specialization inherited by ECString.
#define wstring VC8WideString
#include "ECBase/ECString.h"
#include <hash_map>
#undef wstring
#define StructReader SoundStructReader
#define vector SoundVector
#include "EC/Cutscene/Actor/ActionSound.h"
#undef vector
#undef StructReader

// The consolidated headers still contain private copies of their dependencies.
#define std StructReaderStd
#define TemplateView ReaderTemplateView
#define ImageView ReaderImageView
#define ListReader ReaderListView
#include "Gff4/StructReader.h"
#undef ListReader
#undef ImageView
#undef TemplateView
#undef std

#define StructReader ListElement
#include "Gff4/ListReader.h"
#undef StructReader

#define std PlacementStd
#define stdext PlacementStdExt
#define ECBase PlacementBase
#define StructReader PlacementReader
#define ListReader PlacementList
#include "EC/ModelPlacement.h"
#undef ListReader
#undef StructReader
#undef ECBase
#undef stdext
#undef std
typedef __m128 Vec4A;
struct ViewStorage : Gff4::TemplateView { ViewStorage() {} };

// GetTemplateView fills a full TemplateView through its output argument.
#define TEMPLATE_VIEW(reader) \
    reinterpret_cast<Gff4::TemplateView*>((reader).GetTemplateView(&ViewStorage()))

namespace Math {
struct Vector4f { float x, y, z, w;
    Vector4f() {}
    __forceinline Vector4f& operator=(const Vector4f& o) { x=o.x; y=o.y; z=o.z; w=o.w; return *this; }
};

}

typedef stdext::hash_map<std::wstring, Math::Vector4f> PlacementColors;
template<> Math::Vector4f& PlacementColors::operator[](const std::wstring&);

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

    defaults.x = 0.0f; defaults.y = 0.0f; defaults.z = 0.0f;

    void* fld;
    rd->ReadFloatVector3(&v80, TEMPLATE_VIEW(*rd)->FindFieldById(4), &defaults.x);
    defaults.x = 0.0f; defaults.y = 0.0f; defaults.z = 0.0f; defaults.w = 1.0f;
    *(Vec4A*)&rec->unk0 = *(Vec4A*)&v80;

    Math::Vector4f* q = (Math::Vector4f*)rd->ReadFloatVector4ById(&Math::Vector4f(), 5, &defaults.x);
    *(Math::Vector4f*)&rec->unk0.unk10 = *q;

    rec->unk13d = (reinterpret_cast<const ECBase::ECString&>(rec->unkB0).size() > 4 && ((ECBase::ECString*)&(*(std::wstring*)&rec->unkB0).substr(0, 4))->EqualsNoCase(L"prp_")) ? 1 : 0;

    rec->unk0.unk20 = 1.0f;
    fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xbf3);
    if (fld != 0) {
        float d8 = 0.0f;
        fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xbf3);
        rec->unk0.unk20 = rd->ReadFloat(fld, &d8);
    }

    fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xdb0);
    if (fld != 0) {
        const wchar_t* def = 0;
        fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xdb0);
        const wchar_t* s = (const wchar_t*)rd->ReadStringPtr(fld, &def);
        ((ECBase::ECString*)&rec->unk24)->Assign(s);
    }

    fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xdb1);
    if (fld != 0) {
        const wchar_t* def = 0;
        fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xdb1);
        const wchar_t* s = (const wchar_t*)rd->ReadStringPtr(fld, &def);
        ((ECBase::ECString*)&rec->unk40)->Assign(s);
    }

    fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xc25);
    if (fld != 0) {
        unsigned char d1 = 0;
        fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xc25);
        rec->unk13c = rd->ReadByte(fld, &d1);
    }

    fld = TEMPLATE_VIEW(*rd)->FindFieldById(0xdb2);
    Gff4::ListReader list;
    rd->ReadList(&list, fld);
    unsigned int count;
    count = list.first ? *list.first : 0;
    _ReadWriteBarrier();

    unsigned int i = 0;
    if (i < count) {
        defaults.x = 0.0f; defaults.y = 0.0f; defaults.z = 0.0f; defaults.w = 1.0f; stringDefault = 0;
        do {
            Gff4::ListElement element = list.GetStructElement(i);
            Gff4::StructReader& elem = reinterpret_cast<Gff4::StructReader&>(element);
            fld = TEMPLATE_VIEW(elem)->FindFieldById(0xdb3);
            const wchar_t* ps = (const wchar_t*)elem.ReadStringPtr(fld, &stringDefault);
            {
            std::wstring key(ps);
            Aligned4 value;
            elem.ReadFloatVector4(&value, TEMPLATE_VIEW(elem)->FindFieldById(0xdb4), &defaults.x);
            Math::VectorUA4f src((const void*)&value);
            ((Math::VectorUA4f*)&reinterpret_cast<PlacementColors&>(rec->overrides)[key])->Math::VectorUA4f::VectorUA4f((const void*)&src);
            }
            ++i;
        } while (i < count);
    }

    rec->ReadLightmapAtlases(reinterpret_cast<Gff4::PlacementReader*>(rd));
}
}
