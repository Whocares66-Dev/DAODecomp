#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)
#undef TemplateView
#define wstring wstring_real
#define ECString NativeECString
#include "ECBase/ECString.h"
#undef ECString
#undef wstring
extern ECBase::ECString g_emptyString;

class String {
public:
    float WideToFloat();
};

struct AttributeName : std::wstring {
    explicit AttributeName(const wchar_t* name) : std::wstring(name) {}
};

__forceinline const ECBase::ECString& StrRef(const std::wstring& v) { return (const ECBase::ECString&)v; }

namespace Math {
float __cdecl CapsuleVolume(float length, float radius);
}

__forceinline void SetShapeFloat(Gff4::FlatRef* ref, unsigned id, float value) { int tmp[4]; ref->SetFloatField(((Gff4::TemplateView*)ref->GetTemplateView(tmp))->FindFieldById(id), &value); }

namespace GraphicsStructures {
class GraphicsStructures {
public:
    char pad0[0xbc];
    float volume;
    void ReadXMLShapeCapsule(void* xmlNode, void* flatRef);
};
}

// FUNCTION: 0x00599130
void GraphicsStructures::GraphicsStructures::ReadXMLShapeCapsule(void* xmlNode, void* flatRef)
{
    SetShapeFloat((Gff4::FlatRef*)flatRef, 0x17b8, ((String*)&((XML_Document_Node*)xmlNode)->GetAttribute(StrRef(AttributeName(L"Radius")), g_emptyString))->WideToFloat());
    SetShapeFloat((Gff4::FlatRef*)flatRef, 0x17b9, ((String*)&((XML_Document_Node*)xmlNode)->GetAttribute(StrRef(AttributeName(L"Height")), g_emptyString))->WideToFloat());
    volume = Math::CapsuleVolume(
        ((String*)&((XML_Document_Node*)xmlNode)->GetAttribute(StrRef(AttributeName(L"Height")), g_emptyString))->WideToFloat(),
        ((String*)&((XML_Document_Node*)xmlNode)->GetAttribute(StrRef(AttributeName(L"Radius")), g_emptyString))->WideToFloat());
}



