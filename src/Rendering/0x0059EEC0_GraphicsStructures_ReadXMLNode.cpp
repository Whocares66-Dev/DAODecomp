#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include <utility>
#include "XMLParser3000/XMLNodeBuilder.h"
// The XML header carries legacy string declarations; isolate them from STL.
namespace XMLHeader {
namespace std { using ::std::vector; using ::std::pair; }
// Expose the legacy string's inline storage as wide characters so MSVC
// applies the original stack-buffer classification; instance layout is unchanged.
#define raw allocator; wchar_t buffer[8]; typedef int raw
#include "XML_Document_Node.h"
#undef raw
}
using XMLHeader::XML_Document_Node;
class String : public XMLHeader::std::wstring {
public:
    __forceinline String(const wchar_t* s) : XMLHeader::std::wstring(s) {}
    __forceinline String(const std::wstring& s) : XMLHeader::std::wstring(reinterpret_cast<const XMLHeader::std::wstring&>(s)) {}
    int WideToLong();
    long WideToLongSigned();
};
class AttributeName : public String {
public:
    __forceinline AttributeName(const wchar_t* s) : String(s) {}
};
__forceinline ECBase::ECString& GetAttribute(XML_Document_Node* node, const AttributeName& name, ECBase::ECString& fallback) {
    return reinterpret_cast<ECBase::ECString&>(node->GetAttribute(
        reinterpret_cast<const XMLHeader::ECBase::ECString&>(name),
        reinterpret_cast<XMLHeader::ECBase::ECString&>(fallback)));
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
            idx = ((String*)indexAttr)->WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= unkD0) n = unkD0;
            unkD0 = n;
        }
        if (boneAttr->size() != 0) {
            idx = ((String*)boneAttr)->WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= unkD0) n = unkD0;
            unkD0 = n;
        }
        SetDword(out, 0x186e, idx);
    }
}





