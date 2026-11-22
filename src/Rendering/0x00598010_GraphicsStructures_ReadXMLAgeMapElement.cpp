#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy TemplateView declaration supplied by FlatRef.h.
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)
#undef TemplateView

extern std::wstring g_emptyString;

class String {
public:
    float WideToFloat();
};

class GraphicsStructures {
public:
    void ParseVector3Text(std::wstring* text, float* out);
    void ReadXMLAgeMapElement(XML_Document_Node* xmlNode, Gff4::FlatRef* flatRef);
};

struct __declspec(align(16)) Vec4f {
    float v[4];
};

// FUNCTION: 0x00598010
void GraphicsStructures::ReadXMLAgeMapElement(XML_Document_Node* xmlNode, Gff4::FlatRef* flatRef)
{
    Vec4f rgba;
    Vec4f colorBox;
    float copy[4];
    float* color = colorBox.v;
    color[0] = 0.0;
    color[1] = 0.0;
    color[2] = 0.0;
    {
        std::wstring name(L"Color");
        ParseVector3Text(&xmlNode->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString), color);
    }
    {
        std::wstring name(L"Alpha");
        rgba.v[0] = color[0];
        rgba.v[1] = color[1];
        rgba.v[2] = color[2];
        rgba.v[3] = ((String*)&xmlNode->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString))->WideToFloat();
        copy[0] = rgba.v[0];
        copy[1] = rgba.v[1];
        copy[2] = rgba.v[2];
        copy[3] = rgba.v[3];
    }
    {
        std::wstring name(L"PercentLifeElapsed");
        int tmp[4];
        rgba.v[3] = ((String*)&xmlNode->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString))->WideToFloat();
        flatRef->SetFloatField(((Gff4::TemplateView*)flatRef->GetTemplateView(tmp))->FindFieldById(0x1798), &rgba.v[3]);
    }
    {
        std::wstring name(L"XScale");
        int tmp[4];
        rgba.v[3] = ((String*)&xmlNode->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString))->WideToFloat();
        flatRef->SetFloatField(((Gff4::TemplateView*)flatRef->GetTemplateView(tmp))->FindFieldById(0x1799), &rgba.v[3]);
    }
    {
        std::wstring name(L"YScale");
        int tmp[4];
        rgba.v[3] = ((String*)&xmlNode->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString))->WideToFloat();
        flatRef->SetFloatField(((Gff4::TemplateView*)flatRef->GetTemplateView(tmp))->FindFieldById(0x179a), &rgba.v[3]);
    }
    {
        int tmp[4];
        flatRef->SetDword4Field(((Gff4::TemplateView*)flatRef->GetTemplateView(tmp))->FindFieldById(0x179b), (unsigned int*)copy);
    }
}
