#include "Gff4/TemplateView.h"
namespace Gff4 { class FlatRef { public: void SetStringField(unsigned int, void*); void SetByteField(void*, const unsigned char*); void SetDwordField(void*, const unsigned int*); void* GetTemplateView(void*); }; }
namespace std {
class wstring {
public:
    int allocator;
    wchar_t buffer[8];
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
};
}
class String : public std::wstring {
public:
    __forceinline String(const wchar_t* s) : std::wstring(s) {}
    __forceinline String(const String& s) : std::wstring(s) {}
    int WideToLong();
    long WideToLongSigned();
};
namespace ECBase { class ECString : public String { public: __forceinline ECString(const wchar_t* s) : String(s) {} }; }
class XML_Document_Node {
public:
    ECBase::ECString& GetAttribute(const ECBase::ECString&, ECBase::ECString&);
};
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
    out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    String material(node->GetAttribute(L"SoundMaterialType", g_emptyString));
    unsigned char value = (unsigned char)material.WideToLong();
    SetByte(out, 0x18ba, value);
    if (flag) {
        ECBase::ECString* indexAttr = &node->GetAttribute(L"Index", g_emptyString);
        ECBase::ECString* boneAttr = &node->GetAttribute(L"BoneIndex", g_emptyString);
        unsigned int idx;
        if (indexAttr->size != 0 ? (idx = -1, true) : (idx = -1, false)) {
            idx = ((String*)indexAttr)->WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= unkD0) n = unkD0;
            unkD0 = n;
        }
        if (boneAttr->size != 0) {
            idx = ((String*)boneAttr)->WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= unkD0) n = unkD0;
            unkD0 = n;
        }
        SetDword(out, 0x186e, idx);
    }
}

