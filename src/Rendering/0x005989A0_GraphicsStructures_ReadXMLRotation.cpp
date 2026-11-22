#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// FlatRef.h also supplies a minimal TemplateView declaration.
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)
#undef TemplateView

class GraphicsStructures {
public:
    int unk0;
    void ParseVector4Text(const std::wstring& text, float* out);
    void ReadXMLRotation(void* xmlNode, void* flatRef);
};

struct RotationText {
    int data[7];
    __forceinline RotationText(XML_Document_Node* node, const std::wstring*& result) { result = (const std::wstring*)node->GetText(data); }
    __forceinline ~RotationText() { ((std::wstring*)data)->~wstring(); }
};

// FUNCTION: 0x005989A0
void GraphicsStructures::ReadXMLRotation(void* xmlNode, void* flatRef)
{
    float v[4];
    int view[4];
    const std::wstring* text;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    ParseVector4Text((RotationText((XML_Document_Node*)xmlNode, text), *text), v);
    ((Gff4::FlatRef*)flatRef)->SetFloat4Field(
        ((Gff4::TemplateView*)((Gff4::FlatRef*)flatRef)->GetTemplateView(view))->FindFieldById(0x17a0),
        v);
}



