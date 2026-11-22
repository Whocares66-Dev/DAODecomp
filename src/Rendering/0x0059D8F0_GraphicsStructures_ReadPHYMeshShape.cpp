#include <windows.h>
// Keep the VC8 string specialization separate from the XML string ABI.
#define wstring VC8_wstring
#include "ECBase/ECString.h"
#undef wstring
#include "Gff4/FlatRef.h"
#define ECString XML_ECString
#include "XML_Document_Node.h"
#undef ECString
#include "Physics/MemoryStream.h"
inline NxStream::~NxStream() {}
class String {
public:
    char storage[28];
    void FUN_004C0D90(); // std::wstring default construction at this address
    __forceinline String() { FUN_004C0D90(); }
    __forceinline ~String() { text().~wstring(); }
    std::wstring& text() { return *(std::wstring*)storage; }
    int WideToLong();
    float WideToFloat();
};

// This operation is not yet exposed by FlatRef.h.
struct FlatFileByteArrayOperations {
    int FUN_00580260(unsigned int count, const void* src);
};

extern const wchar_t g_emptyString[];

class GraphicsStructures {
public:
    char pad0[0x5c];
    std::vector<unsigned int> vecA;
    std::vector<unsigned int> vecB;
    char pad1[0x9c - 0x7c];
    bool flagA;
    bool flagB;
    Physics::MemoryStream* CookPHYMeshShape(void* vertices, void* indices, bool convex, int axis, float extent);
    void ReadPHYMeshShape(XML_Document_Node* xml, Gff4::FlatRef* flat);
};

// FUNCTION: 0x0059D8F0
void GraphicsStructures::ReadPHYMeshShape(XML_Document_Node* xml, Gff4::FlatRef* flat)
{
    String value;
    unsigned int heightAxis;
    float heightExtent;
    {
        unsigned int meshFlags;
        {
            std::wstring name(L"HeightAxis");
            value.text() = xml->GetAttribute((const ECBase::XML_ECString&)name, (ECBase::XML_ECString&)g_emptyString);
        }
        if (value.text().length == 0) {
            heightAxis = 0;
        } else {
            heightAxis = value.WideToLong();
        }
        {
            std::wstring name(L"HeightExtent");
            value.text() = xml->GetAttribute((const ECBase::XML_ECString&)name, (ECBase::XML_ECString&)g_emptyString);
        }
        if (value.text().length == 0) {
            heightExtent = 0.0f;
        } else {
            heightExtent = value.WideToFloat();
        }
        meshFlags = 0;
        bool isSSC;
        {
            std::wstring name(L"MeshFlags");
            isSSC = ((ECBase::ECString*)&xml->GetAttribute((const ECBase::XML_ECString&)name, (ECBase::XML_ECString&)g_emptyString))->EqualsNoCase(L"SSC");
        }
        if (isSSC) meshFlags = 1;
        {
            unsigned int view[4];
            flat->SetDwordField(((Gff4::TemplateView*)flat->GetTemplateView(view))->FindFieldById(0x17ba), &meshFlags);
        }
        {
            unsigned int view[4];
            flat->SetDwordField(((Gff4::TemplateView*)flat->GetTemplateView(view))->FindFieldById(0x17bb), &heightAxis);
        }
        {
            unsigned int view[4];
            flat->SetFloatField(((Gff4::TemplateView*)flat->GetTemplateView(view))->FindFieldById(0x17bc), &heightExtent);
        }
    }
    if (flagB && flagA) {
        Physics::MemoryStream* ms = CookPHYMeshShape(&vecA, &vecB, false, heightAxis, heightExtent);
        if (ms != 0) {
            Physics::MemoryStream* s = ms;
            Physics::MemoryReadStream buf = s->MakeReadStream();
            Gff4::FlatFile* file = flat->file;
            int id = ((FlatFileByteArrayOperations*)file)->FUN_00580260(buf.unkC, (const void*)buf.unk4);
            flat->SetOffsetFieldById(0x17bd, id);
            delete s;
        }
    }
    vecA.clear();
    vecB.clear();
    flagA = false;
    flagB = false;
}




