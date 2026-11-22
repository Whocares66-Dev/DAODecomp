#include <windows.h>
#include <xmmintrin.h>
#include "Gff4/TemplateView.h"
#include "XML_Document_Node.h"
// Isolate the older view declaration supplied by FlatRef.h.
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"
#undef TemplateView

extern std::wstring g_emptyString;

class String {
public:
    float WideToFloat();
};

struct TemplateViewTemporary {
    Gff4::TemplateView view;
    __forceinline TemplateViewTemporary() {}
};
__forceinline void* FindField(Gff4::FlatRef* ref, unsigned id, const TemplateViewTemporary& out = TemplateViewTemporary()) {
    return ((Gff4::TemplateView*)ref->GetTemplateView((void*)&out))->FindFieldById(id);
}

namespace Math {
float __cdecl BoxVolume(float* extents);
}

class GraphicsStructures {
public:
    int pad0[47];
    float unkBC;
    void ReadXMLShapeBox(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x00598FD0
void GraphicsStructures::ReadXMLShapeBox(void* xmlNode, void* flatRef)
{
    __declspec(align(16)) float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    {
        {
            std::wstring name(L"DimX");
            v[0] = ((String*)&((XML_Document_Node*)xmlNode)->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString))->WideToFloat();
        }
        {
            std::wstring name(L"DimY");
            v[1] = ((String*)&((XML_Document_Node*)xmlNode)->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString))->WideToFloat();
        }
        {
            std::wstring name(L"DimZ");
            v[2] = ((String*)&((XML_Document_Node*)xmlNode)->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString))->WideToFloat();
        }
    }
    v[3] = 0.0f;

    ((Gff4::FlatRef*)flatRef)->SetVector4Field(FindField((Gff4::FlatRef*)flatRef, 0x17b7), v);
    this->unkBC = Math::BoxVolume(v);
}






