// Candidate for 0x0059FB00 GraphicsStructures::ReadXMLIrradianceMap.
// Keep the XML header's auxiliary string separate from the shared string
// declaration, which also supplies the narrow-text constructor used here.
#define wstring wstring_real
#include <vector>
#include <utility>
#undef wstring
#include <string.h>
#include "XMLParser3000/XMLNodeBuilder.h"
namespace XMLDocumentHeaderStd {
    using std::vector;
    using std::pair;
}
#define std XMLDocumentHeaderStd
#include "XML_Document_Node.h"
#undef std
#include "StdWString.h"
#include "Gff4/TemplateView.h"
// FlatRef's auxiliary view declaration overlaps the complete view header.
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"
#undef TemplateView

extern std::wstring g_emptyString;

__declspec(align(16)) struct Matrix4Buffer {
    float m[16];
};

class GraphicsStructures {
public:
    void ParseMatrix4Text(std::wstring* text, float* out);
    void ReadXMLIrradianceMap(XML_Document_Node* node, Gff4::FlatRef* out);
};

// FUNCTION: 0x0059FB00
void GraphicsStructures::ReadXMLIrradianceMap(XML_Document_Node* node, Gff4::FlatRef* out)
{
    Matrix4Buffer mtx;
    {
        std::wstring name("ResName");
        out->SetStringField(0x186d, &node->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString));
    }
    {
        std::wstring zero(L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
        std::wstring red(L"MatrixRed");
        ParseMatrix4Text((std::wstring*)&node->GetAttribute((const ECBase::ECString&)red, (ECBase::ECString&)zero), mtx.m);
    }
    {
        Gff4::TemplateView view;
        out->SetFloat16Field((unsigned int)((Gff4::TemplateView*)out->GetTemplateView(&view))->FindFieldById(0x18c0), mtx.m);
    }
    {
        std::wstring zero(L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
        std::wstring green(L"MatrixGreen");
        ParseMatrix4Text((std::wstring*)&node->GetAttribute((const ECBase::ECString&)green, (ECBase::ECString&)zero), mtx.m);
    }
    {
        Gff4::TemplateView view;
        out->SetFloat16Field((unsigned int)((Gff4::TemplateView*)out->GetTemplateView(&view))->FindFieldById(0x18c1), mtx.m);
    }
    {
        std::wstring zero(L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
        std::wstring blue(L"MatrixBlue");
        ParseMatrix4Text((std::wstring*)&node->GetAttribute((const ECBase::ECString&)blue, (ECBase::ECString&)zero), mtx.m);
    }
    {
        Gff4::TemplateView view;
        out->SetFloat16Field((unsigned int)((Gff4::TemplateView*)out->GetTemplateView(&view))->FindFieldById(0x18c2), mtx.m);
    }
}


