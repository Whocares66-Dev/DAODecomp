#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// FlatRef also carries a legacy TemplateView declaration.
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)
#undef TemplateView

extern std::wstring g_emptyString;

class String {
public:
    float WideToFloat();
};

namespace Math {
float __cdecl SphereVolume(float radius);
}

class GraphicsStructures {
public:
    int pad0[0x2f];
    float volume;
    void ReadXMLShapeSphere(void* xmlNode, void* flatRef);
};

__forceinline void SetFloat(Gff4::FlatRef* ref, unsigned id, float v)
{
    int view[4];
    ref->SetFloatField(((Gff4::TemplateView*)ref->GetTemplateView(view))->FindFieldById(id), &v);
}

// FUNCTION: 0x00599300
void GraphicsStructures::ReadXMLShapeSphere(void* xmlNode, void* flatRef)
{
    XML_Document_Node* node = (XML_Document_Node*)xmlNode;
    {
        std::wstring name(L"Radius");
        String* sb = (String*)&node->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString);
        SetFloat((Gff4::FlatRef*)flatRef, 0x17b8, sb->WideToFloat());
    }
    {
        std::wstring name(L"Radius");
        String* sb = (String*)&node->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString);
        volume = Math::SphereVolume(sb->WideToFloat());
    }
}
