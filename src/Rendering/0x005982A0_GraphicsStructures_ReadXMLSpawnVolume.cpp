#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const std::wstring& s) : std::wstring(s) {}
    char EqualsNoCase(const wchar_t* s);
};
}

class String : public std::wstring {
public:
    float WideToFloat();
    int WideToLong();
};

extern String g_emptyString;

namespace Gff4 {

struct FieldBuf {
    int a, b, c, d;
};
class FlatRef {
public:
    TemplateView* GetTemplateView(FieldBuf* out);
    void SetFloatField(void* fieldRef, const float& value);
    void SetVector4Field(void* fieldRef, const float* value);
    void SetVector4FieldById(int fieldId, const float* value);
    void SetByteField(void* fieldRef, const unsigned char& value);
};
}

class XML_Document_Node {
public:
    String* GetAttribute(const std::wstring& name, const std::wstring& def);
};

struct __declspec(align(16)) V4 { float x, y, z, w; };

class GraphicsStructures {
public:
    void ParseVector3Text(const std::wstring& text, float* out);
    void ReadXMLSpawnVolume(void* xmlNode, void* flatRef);
};

struct WTmp : std::wstring {
    WTmp(const wchar_t* s) : std::wstring(s) {}
};

// FUNCTION: 0x005982A0
void GraphicsStructures::ReadXMLSpawnVolume(void* xmlNode, void* flatRef)
{
    XML_Document_Node* node = (XML_Document_Node*)xmlNode;
    Gff4::FlatRef* flat = (Gff4::FlatRef*)flatRef;
    Gff4::FieldBuf tmp;
    struct { V4 axisv, maxcv, mincv; } vectors;
    float* axis = (float*)&vectors.axisv;
    float* minc = (float*)&vectors.mincv;
    float* maxc = (float*)&vectors.maxcv;
    ECBase::ECString type(*node->GetAttribute(WTmp(L"SpawnVolumeType"), WTmp(L"Mesh")));
    int kind = 0;
    axis[0] = 0.0f; axis[1] = 0.0f; axis[2] = 0.0f;
    minc[0] = 0.0f; minc[1] = 0.0f; minc[2] = 0.0f;
    maxc[0] = 0.0f; maxc[1] = 0.0f; maxc[2] = 0.0f;
    if (type.EqualsNoCase(L"Sphere") == 1) {
        kind = 1;
        flat->SetFloatField(flat->GetTemplateView(&tmp)->FindFieldById(0x188e),
            node->GetAttribute(WTmp(L"Radius"), WTmp(L"1"))->WideToFloat());
    } else if (type.EqualsNoCase(L"Cylinder") == 1) {
        kind = 2;
        ParseVector3Text(*node->GetAttribute(WTmp(L"Axis"), WTmp(L"0 0 1")), axis);
        flat->SetFloatField(flat->GetTemplateView(&tmp)->FindFieldById(0x188e),
            node->GetAttribute(WTmp(L"Radius"), WTmp(L"1"))->WideToFloat());
        flat->SetFloatField(flat->GetTemplateView(&tmp)->FindFieldById(0x188f),
            node->GetAttribute(WTmp(L"Length"), WTmp(L"1"))->WideToFloat());
        flat->SetVector4Field(flat->GetTemplateView(&tmp)->FindFieldById(0x1890), axis);
    } else if (type.EqualsNoCase(L"Box") == 1) {
        kind = 3;
        ParseVector3Text(*node->GetAttribute(WTmp(L"MinCorner"), WTmp(L"0 0 0")), minc);
        ParseVector3Text(*node->GetAttribute(WTmp(L"MaxCorner"), WTmp(L"1 1 1")), maxc);
        flat->SetVector4FieldById(0x1891, minc);
        flat->SetVector4FieldById(0x1892, maxc);
    }
    flat->SetByteField(flat->GetTemplateView(&tmp)->FindFieldById(0x188d), (unsigned char)kind);
    flat->SetByteField(flat->GetTemplateView(&tmp)->FindFieldById(0x179d),
        (unsigned char)(node->GetAttribute(WTmp(L"SpawnWithinVolume"), g_emptyString)->WideToLong() != 0));
    flat->SetByteField(flat->GetTemplateView(&tmp)->FindFieldById(0x179e),
        (unsigned char)(node->GetAttribute(WTmp(L"InvertSpawnVolumeNormals"), g_emptyString)->WideToLong() != 0));
    flat->SetByteField(flat->GetTemplateView(&tmp)->FindFieldById(0x1893),
        (unsigned char)(node->GetAttribute(WTmp(L"UseVolumeNormalsForDirection"), g_emptyString)->WideToLong() != 0));
}
