#include <windows.h>
#include <xmmintrin.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern std::wstring g_emptyString;

class String {
public:
    float WideToFloat();
};

class XML_Document_Node {
public:
    void* GetAttribute(std::wstring* name, std::wstring* defaultValue);
};

namespace Gff4 {
class TemplateView {
public:
    int pad[4];
    void* FindFieldById(unsigned int fieldId);
};
class FlatRef {
public:
    TemplateView GetTemplateView();
    void SetVector4Field(void* field, const float* v);
};
}

namespace Math {
float __cdecl BoxVolume(float* extents);
}

class GraphicsStructures {
public:
    int pad0[47];
    float unkBC;
    void ReadXMLShapeBox(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x00598FD0
void GraphicsStructures::ReadXMLShapeBox(void* xmlNode, void* flatRef)
{
    __declspec(align(16)) float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    {
        {
            std::wstring name(L"DimX");
            v[0] = ((String*)((XML_Document_Node*)xmlNode)->GetAttribute(&name, &g_emptyString))->WideToFloat();
        }
        {
            std::wstring name(L"DimY");
            v[1] = ((String*)((XML_Document_Node*)xmlNode)->GetAttribute(&name, &g_emptyString))->WideToFloat();
        }
        {
            std::wstring name(L"DimZ");
            v[2] = ((String*)((XML_Document_Node*)xmlNode)->GetAttribute(&name, &g_emptyString))->WideToFloat();
        }
    }
    v[3] = 0.0f;

    ((Gff4::FlatRef*)flatRef)->SetVector4Field(((Gff4::FlatRef*)flatRef)->GetTemplateView().FindFieldById(0x17b7), v);
    this->unkBC = Math::BoxVolume(v);
}






