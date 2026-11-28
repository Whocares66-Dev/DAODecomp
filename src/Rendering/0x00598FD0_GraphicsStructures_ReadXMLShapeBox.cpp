#include <windows.h>
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include "Gff4/TemplateView.h"
#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

struct TemplateViewTemporary
{
    Gff4::TemplateView view;
    __forceinline TemplateViewTemporary()
    {
    }
};
__forceinline void *FindField(Gff4::FlatRef *ref, unsigned id,
                              const TemplateViewTemporary &out = TemplateViewTemporary())
{
    return ((Gff4::TemplateView *)ref->GetTemplateView((void *)&out))->FindFieldById(id);
}

namespace Math
{
float __cdecl BoxVolume(float *extents);
}

class GraphicsStructures
{
  public:
    int pad0[47];
    float unkBC;
    void ReadXMLShapeBox(void *xmlNode, void *flatRef);
};

// FUNCTION: 0x00598FD0
void GraphicsStructures::ReadXMLShapeBox(void *xmlNode, void *flatRef)
{
    __declspec(align(16)) float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    {
        {
            v[0] = ((ECBase::ECString *)&((XML_Document_Node *)xmlNode)->GetAttribute(L"DimX", g_emptyString))
                       ->WideToFloat();
        }
        {
            v[1] = ((ECBase::ECString *)&((XML_Document_Node *)xmlNode)->GetAttribute(L"DimY", g_emptyString))
                       ->WideToFloat();
        }
        {
            v[2] = ((ECBase::ECString *)&((XML_Document_Node *)xmlNode)->GetAttribute(L"DimZ", g_emptyString))
                       ->WideToFloat();
        }
    }
    v[3] = 0.0f;

    ((Gff4::FlatRef *)flatRef)->SetVector4Field(FindField((Gff4::FlatRef *)flatRef, 0x17b7), v);
    this->unkBC = Math::BoxVolume(v);
}
