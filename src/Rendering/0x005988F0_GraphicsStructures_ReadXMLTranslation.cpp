#include <windows.h>
#include "XML_Document_Node.h" // verified class header (tools/adopt.py)
#include "Gff4/FlatRef.h"      // verified class header (tools/adopt.py)

struct XMLTextResult
{
    wchar_t storage[14];

    __forceinline XMLTextResult(XML_Document_Node *node, const ECBase::ECString *&result)
    {
        result = (const ECBase::ECString *)node->GetText(storage);
    }
    __forceinline ~XMLTextResult()
    {
        ((ECBase::ECString *)storage)->~ECString();
    }
};

class GraphicsStructures
{
  public:
    void ParseVector4Text(const ECBase::ECString &text, float *out);
    void ReadXMLTranslation(void *xmlNode, void *flatRef);
};

// FUNCTION: 0x005988F0
void GraphicsStructures::ReadXMLTranslation(void *xmlNode, void *flatRef)
{
    int tmp[4];
    __declspec(align(16)) float value[4];
    value[0] = 0.0f;
    value[1] = 0.0f;
    value[2] = 0.0f;
    value[3] = 1.0f;
    const ECBase::ECString *text;
    this->ParseVector4Text((XMLTextResult((XML_Document_Node *)xmlNode, text), *text), value);
    Gff4::FlatRef *ref = (Gff4::FlatRef *)flatRef;
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(tmp))->FindFieldById(0x179f), value);
}
