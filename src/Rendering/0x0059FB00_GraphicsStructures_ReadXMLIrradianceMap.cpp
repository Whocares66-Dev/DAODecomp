// Candidate for 0x0059FB00 GraphicsStructures::ReadXMLIrradianceMap.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    wstring(const wchar_t* text);
    ~wstring();
};
}

extern std::wstring g_emptyString;

namespace Gff4 {
class TemplateView {
public:
    int data[4];
    unsigned int FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    void SetStringField(unsigned int fieldId, void* text);
    void SetFloat16Field(unsigned int fieldId, float* matrix);
    TemplateView GetTemplateView();
};
}

class XML_Document_Node {
public:
    std::wstring* GetAttribute(std::wstring* name, std::wstring* defaultValue);
};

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
        out->SetStringField(0x186d, node->GetAttribute(&name, &g_emptyString));
    }
    {
        std::wstring zero(L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
        std::wstring red(L"MatrixRed");
        ParseMatrix4Text(node->GetAttribute(&red, &zero), mtx.m);
    }
    {
        int stale[7];
        out->SetFloat16Field(out->GetTemplateView().FindFieldById(0x18c0), mtx.m);
    }
    {
        std::wstring zero(L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
        std::wstring green(L"MatrixGreen");
        ParseMatrix4Text(node->GetAttribute(&green, &zero), mtx.m);
    }
    {
        int stale[7];
        out->SetFloat16Field(out->GetTemplateView().FindFieldById(0x18c1), mtx.m);
    }
    {
        std::wstring zero(L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
        std::wstring blue(L"MatrixBlue");
        ParseMatrix4Text(node->GetAttribute(&blue, &zero), mtx.m);
    }
    {
        int stale[7];
        out->SetFloat16Field(out->GetTemplateView().FindFieldById(0x18c2), mtx.m);
    }
}


