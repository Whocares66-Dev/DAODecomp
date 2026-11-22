#define wstring HeaderWideString
#include "ECBase/ECString.h"
#undef wstring
#define ECString XMLNodeString
#include "XML_Document_Node.h"
#undef ECString
#include "Gff4/TemplateView.h"
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"
#undef TemplateView

extern ECBase::ECString g_emptyString;

class String : public std::wstring {
public:
    __forceinline String(const wchar_t* text) : std::wstring(text) {}
    int WideToLong();
};

struct TemplateViewTemporary {
    Gff4::TemplateView view;
    __forceinline TemplateViewTemporary() {}
};

__forceinline void SetDwordField(Gff4::FlatRef* ref, unsigned fieldId, unsigned value,
    const TemplateViewTemporary& temp = TemplateViewTemporary())
{
    ref->SetDwordField(((Gff4::TemplateView*)ref->GetTemplateView((void*)&temp))->FindFieldById(fieldId), &value);
}

void Gff4::FlatRef::SetByteField(void* field, const unsigned char* value)
{
    if (field)
        *static_cast<unsigned char*>(GetFieldPtr(field)) = *value;
}

__forceinline void SetByteField(Gff4::FlatRef* ref, unsigned fieldId, unsigned char value,
    const TemplateViewTemporary& temp = TemplateViewTemporary())
{
    ref->SetByteField(((Gff4::TemplateView*)ref->GetTemplateView((void*)&temp))->FindFieldById(fieldId), &value);
}

class GraphicsStructures {
public:
    int ParseEmitterAttachmentType(const ECBase::ECString& name);
    void ReadXMLEmitterAttachment(XML_Document_Node* node, Gff4::FlatRef* out);
};

// FUNCTION: 0x005A2190
void GraphicsStructures::ReadXMLEmitterAttachment(XML_Document_Node* node, Gff4::FlatRef* out)
{
    SetDwordField(out, 0x1866, ParseEmitterAttachmentType((const ECBase::ECString&)node->GetAttribute((const ECBase::XMLNodeString&)String(L"Type"), (ECBase::XMLNodeString&)g_emptyString)));
    out->SetStringField(0x1867, &node->GetAttribute((const ECBase::XMLNodeString&)String(L"Name"), (ECBase::XMLNodeString&)g_emptyString));
    SetByteField(out, 0x18c6, ((String*)&node->GetAttribute((const ECBase::XMLNodeString&)String(L"SpawnOnSurface"), (ECBase::XMLNodeString&)g_emptyString))->WideToLong() != 0);
    SetByteField(out, 0x18c7, ((String*)&node->GetAttribute((const ECBase::XMLNodeString&)String(L"UseNormalForVelocity"), (ECBase::XMLNodeString&)g_emptyString))->WideToLong() != 0);
}
