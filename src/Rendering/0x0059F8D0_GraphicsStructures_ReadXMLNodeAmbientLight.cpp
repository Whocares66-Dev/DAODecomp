#include <windows.h>
#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)

extern int g_emptyString;

class String {
public:
    int WideToLongSigned();
};

class GraphicsStructures {
public:
    void ParseVector3Text(void* text, float* out);
    void ReadXMLNodeAmbientLight(void* node, void* out);
};

// FUNCTION: 0x0059F8D0
void GraphicsStructures::ReadXMLNodeAmbientLight(void* node, void* out)
{
    __declspec(align(16)) float color[4];
    color[0] = 0.0;
    color[1] = 0.0;
    color[2] = 0.0;
    {
        std::wstring colorName(L"Color");
        this->ParseVector3Text(&((XML_Document_Node*)node)->GetAttribute((const ECBase::ECString&)colorName, (ECBase::ECString&)g_emptyString), color);
    }
    float v4[4];
    v4[0] = color[0];
    v4[1] = color[1];
    v4[2] = color[2];
    v4[3] = 1.0f;
    {
        std::wstring nameStr(L"Name");
        ((Gff4::FlatRef*)out)->SetStringField(6000, &((XML_Document_Node*)node)->GetAttribute((const ECBase::ECString&)nameStr, (ECBase::ECString&)g_emptyString));
    }
    {
        int key[4];
        ((Gff4::FlatRef*)out)->SetDword4Field(((Gff4::TemplateView*)((Gff4::FlatRef*)out)->GetTemplateView(key))->FindFieldById(0x177a), (const unsigned int*)v4);
    }
    unsigned char tint;
    {
        std::wstring tintName(L"UseVariationTint");
        int key2[4];
        ((Gff4::FlatRef*)out)->SetByteField(((Gff4::TemplateView*)((Gff4::FlatRef*)out)->GetTemplateView(key2))->FindFieldById(0x18c4),
            &(tint = ((String*)&((XML_Document_Node*)node)->GetAttribute((const ECBase::ECString&)tintName, (ECBase::ECString&)g_emptyString))->WideToLongSigned() != 0));
    }
}
