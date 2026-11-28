#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "XML_Document_Node.h" // verified class header (tools/adopt.py)
#include "Gff4/FlatRef.h"      // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
extern ECBase::ECString g_emptyString;

struct AttributeName : ECBase::ECString
{
    explicit AttributeName(const wchar_t *name) : ECBase::ECString(name)
    {
    }
};

__forceinline const ECBase::ECString &StrRef(const ECBase::ECString &v)
{
    return v;
}

namespace Math
{
float __cdecl CapsuleVolume(float length, float radius);
}

__forceinline void SetShapeFloat(Gff4::FlatRef *ref, unsigned id, float value)
{
    int tmp[4];
    ref->SetFloatField(((Gff4::TemplateView *)ref->GetTemplateView(tmp))->FindFieldById(id), &value);
}

namespace GraphicsStructures
{
class GraphicsStructures
{
  public:
    char pad0[0xbc];
    float volume;
    void ReadXMLShapeCapsule(void *xmlNode, void *flatRef);
};
} // namespace GraphicsStructures

// FUNCTION: 0x00599130
void GraphicsStructures::GraphicsStructures::ReadXMLShapeCapsule(void *xmlNode, void *flatRef)
{
    SetShapeFloat((Gff4::FlatRef *)flatRef, 0x17b8,
                  ((ECBase::ECString *)&((XML_Document_Node *)xmlNode)
                       ->GetAttribute(StrRef(AttributeName(L"Radius")), g_emptyString))
                      ->WideToFloat());
    SetShapeFloat((Gff4::FlatRef *)flatRef, 0x17b9,
                  ((ECBase::ECString *)&((XML_Document_Node *)xmlNode)
                       ->GetAttribute(StrRef(AttributeName(L"Height")), g_emptyString))
                      ->WideToFloat());
    volume = Math::CapsuleVolume(((ECBase::ECString *)&((XML_Document_Node *)xmlNode)
                                      ->GetAttribute(StrRef(AttributeName(L"Height")), g_emptyString))
                                     ->WideToFloat(),
                                 ((ECBase::ECString *)&((XML_Document_Node *)xmlNode)
                                      ->GetAttribute(StrRef(AttributeName(L"Radius")), g_emptyString))
                                     ->WideToFloat());
}
