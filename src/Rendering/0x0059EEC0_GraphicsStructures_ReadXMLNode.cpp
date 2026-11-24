#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include <utility>
#include "XMLParser3000/XMLNodeBuilder.h"
class XML_Document_Node : public XMLParser3000::XMLNodeBuilder {
public:
    ECBase::ECString& GetAttribute(const ECBase::ECString&, ECBase::ECString&);
};
class String : public ECBase::ECString {
public:
    __forceinline String(const ECBase::ECString& s) : ECBase::ECString(s) {}
    int WideToLong();
    long WideToLongSigned();
};
__forceinline ECBase::ECString& GetAttribute(XML_Document_Node* node, const ECBase::ECString& name, ECBase::ECString& fallback) {
    return node->GetAttribute(name, fallback);
}
extern ECBase::ECString g_emptyString;
class GraphicsStructures {
public:
    int pad0[0xd0/4];
    unsigned int unkD0;
    void ReadXMLNode(XML_Document_Node* node, Gff4::FlatRef* out, bool flag);
};
__forceinline void SetByte(Gff4::FlatRef* out, unsigned int id, const unsigned char& value) { int view[4]; out->SetByteField(((Gff4::TemplateView*)out->GetTemplateView(view))->FindFieldById(id), &value); }
__forceinline void SetDword(Gff4::FlatRef* out, unsigned int id, const unsigned int& value) { int view[4]; out->SetDwordField(((Gff4::TemplateView*)out->GetTemplateView(view))->FindFieldById(id), &value); }
// FUNCTION: 0x0059EEC0
void GraphicsStructures::ReadXMLNode(XML_Document_Node* node, Gff4::FlatRef* out, bool flag)
{
    out->SetStringField(6000, &GetAttribute(node, L"Name", g_emptyString));
    String material(GetAttribute(node, L"SoundMaterialType", g_emptyString));
    unsigned char value = (unsigned char)material.WideToLong();
    SetByte(out, 0x18ba, value);
    if (flag) {
        ECBase::ECString* indexAttr = &GetAttribute(node, L"Index", g_emptyString);
        ECBase::ECString* boneAttr = &GetAttribute(node, L"BoneIndex", g_emptyString);
        unsigned int idx;
        if (indexAttr->size() != 0 ? (idx = -1, true) : (idx = -1, false)) {
            idx = ((ECBase::ECString*)indexAttr)->WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= unkD0) n = unkD0;
            unkD0 = n;
        }
        if (boneAttr->size() != 0) {
            idx = ((ECBase::ECString*)boneAttr)->WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= unkD0) n = unkD0;
            unkD0 = n;
        }
        SetDword(out, 0x186e, idx);
    }
}





