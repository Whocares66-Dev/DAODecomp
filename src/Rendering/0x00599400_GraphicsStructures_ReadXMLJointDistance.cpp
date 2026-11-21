#include <xmmintrin.h>
namespace std {
class wstring {
public:
    wchar_t buf[8]; int pad0;
    int length;
    int pad1;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    const wstring& operator=(const wstring& other);
};
}

extern wchar_t g_emptyString[];

class String : public std::wstring {
public:
    String(const wchar_t* s) : std::wstring(s) {}
    int WideToLong(); float WideToFloat();
};

class XML_Document_Node {
public:
    std::wstring* GetAttribute(const std::wstring& name, const wchar_t* defaultValue);
};

#include "Gff4/TemplateView.h"
// FlatRef.h includes <vector>, which conflicts with the std::wstring stand-in.
namespace Gff4 {
class FlatRef {
public:
    void* GetTemplateView(void* out);
    void SetFloatField(void* field, const float* v);
    void SetVector4Field(void* field, const float* v);
    void SetDwordField(void* field, const unsigned int* v);
};
}

__declspec(align(16)) struct Vector4 {
    union { struct { float x, y, z, w; }; __m128 simd; };
    Vector4() {}
    Vector4(float a, float b, float c) : x(a), y(b), z(c) {}
};

class Vector3 {
public:
    static inline Vector4& Zero() {
        static Vector4 s_vector(0.0f, 0.0f, 0.0f);
        return s_vector;
    }
};

class GraphicsStructures {
public:
    void ReadXMLJointDistance(XML_Document_Node* xmlNode, Gff4::FlatRef* flatRef);
    void ParseVector3Text(const std::wstring& text, float* out);
};

// FUNCTION: 0x00599400
void GraphicsStructures::ReadXMLJointDistance(XML_Document_Node* xmlNode, Gff4::FlatRef* flatRef)
{
    Gff4::FlatRef* flat = (Gff4::FlatRef*)flatRef;
    float maxD;
    unsigned int flags;
    float minD;
    Vector4 vec;
    std::wstring text;
    text = *((XML_Document_Node*)xmlNode)->GetAttribute(String(L"Spring"), g_emptyString);
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    if (text.length == 0) {
        vec.simd = Vector3::Zero().simd;
    } else {
        ParseVector3Text(text, &vec.x);
    }
    text = *((XML_Document_Node*)xmlNode)->GetAttribute(String(L"MinDistance"), g_emptyString);
    if (text.length == 0) {
        minD = 0.0f;
    } else {
        minD = ((String*)&text)->WideToFloat();
    }
    text = *((XML_Document_Node*)xmlNode)->GetAttribute(String(L"MaxDistance"), g_emptyString);
    if (text.length == 0) {
        maxD = 0.0f;
    } else {
        maxD = ((String*)&text)->WideToFloat();
    }
    text = *((XML_Document_Node*)xmlNode)->GetAttribute(String(L"DistanceFlags"), g_emptyString);
    if (text.length == 0) {
        flags = 0;
    } else {
        flags = ((String*)&text)->WideToLong();
    }
    {
        int view[7];
        flat->SetFloatField(((Gff4::TemplateView*)flat->GetTemplateView(view))->FindFieldById(0x17de), &minD);
        flat->SetFloatField(((Gff4::TemplateView*)flat->GetTemplateView(view))->FindFieldById(0x17df), &maxD);
        flat->SetVector4Field(((Gff4::TemplateView*)flat->GetTemplateView(view))->FindFieldById(0x17e0), &vec.x);
        flat->SetDwordField(((Gff4::TemplateView*)flat->GetTemplateView(view))->FindFieldById(0x17e1), &flags);
    }
}




