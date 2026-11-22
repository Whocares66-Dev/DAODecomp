#include <windows.h>
// Keep the VC8 vector implementation while declaring the out-of-line string API.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Gff4/TemplateView.h"

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
};
}
namespace ECBase { class ECString { public: bool EqualsNoCase(const wchar_t*); }; }
class String {
public:
    std::wstring text;
    int WideToLong();
    float WideToFloat();
};

namespace Physics {
class MemoryReadStream {
public:
    virtual ~MemoryReadStream() {}
    const void* data;
    int unk8;
    unsigned int size;
};
class MemoryStream {
public:
    virtual ~MemoryStream();
    MemoryReadStream MakeReadStream();
};
}

class XML_Document_Node {
public:
    void* GetAttribute(const std::wstring* name, const wchar_t* def);
};

namespace Gff4 {
class FlatFile {
public:
    int AppendByteArray(unsigned int count, const void* src);
};
class FlatRef {
public:
    FlatFile* file;
    TemplateView GetTemplateView();
    void SetOffsetFieldById(int fieldId, unsigned int offset);
    void SetDwordField(void*, const unsigned int*);
    void SetFloatField(void*, const float*);
};
}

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
            value.text = *(std::wstring*)xml->GetAttribute(&name, g_emptyString);
        }
        if (*(int*)(value.text.pad + 20) == 0) {
            heightAxis = 0;
        } else {
            heightAxis = value.WideToLong();
        }
        {
            std::wstring name(L"HeightExtent");
            value.text = *(std::wstring*)xml->GetAttribute(&name, g_emptyString);
        }
        if (*(int*)(value.text.pad + 20) == 0) {
            heightExtent = 0.0f;
        } else {
            heightExtent = value.WideToFloat();
        }
        meshFlags = 0;
        bool isSSC;
        {
            std::wstring name(L"MeshFlags");
            isSSC = ((ECBase::ECString*)xml->GetAttribute(&name, g_emptyString))->EqualsNoCase(L"SSC");
        }
        if (isSSC) meshFlags = 1;
        flat->SetDwordField(flat->GetTemplateView().FindFieldById(0x17ba), &meshFlags);
        flat->SetDwordField(flat->GetTemplateView().FindFieldById(0x17bb), &heightAxis);
        flat->SetFloatField(flat->GetTemplateView().FindFieldById(0x17bc), &heightExtent);
    }
    if (flagB && flagA) {
        Physics::MemoryStream* ms = CookPHYMeshShape(&vecA, &vecB, false, heightAxis, heightExtent);
        if (ms != 0) {
            Physics::MemoryStream* s = ms;
            Physics::MemoryReadStream buf = s->MakeReadStream();
            Gff4::FlatFile* file = flat->file;
            int id = file->AppendByteArray(buf.size, buf.data);
            flat->SetOffsetFieldById(0x17bd, id);
            delete s;
        }
    }
    vecA.clear();
    vecB.clear();
    flagA = false;
    flagB = false;
}
