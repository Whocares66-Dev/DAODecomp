namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
class ios_base {
public:
    int pad0[0x21];
    ~ios_base();
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
struct FieldBuf {
    int a, b, c, d;
};
class FlatRef {
public:
    TemplateView* GetTemplateView(FieldBuf* out);
    void SetVector4Field(void* fieldRef, const float* value);
};
}

class XML_Document_Node {
public:
    std::wstring GetText();
};

class WideStringStream : public std::ios_base {
public:
    WideStringStream();
    void* ResetWideStringStream(std::wstring s);
};

struct Vec4 {
    float x, y, z, w;
};
struct __declspec(align(16)) Vec4A {
    float x, y, z, w;
};

class GraphicsStructures {
public:
    void ReadVector4FromStream(void* stream, float* out);
    void ReadXMLBoundingBox(void* xmlNode, void* ref);
};

// FUNCTION: 0x0059A2E0
void GraphicsStructures::ReadXMLBoundingBox(void* xmlNode, void* ref)
{
    Gff4::FieldBuf tmp;
    Vec4A hi;
    Vec4 lo;
    hi.x = 0.0f;
    hi.y = 0.0f;
    hi.z = 0.0f;
    hi.w = 1.0f;
    lo.w = 1.0f;
    lo.x = 0.0f;
    lo.y = 0.0f;
    lo.z = 0.0f;
    WideStringStream stream;
    stream.ResetWideStringStream(((XML_Document_Node*)xmlNode)->GetText());
    ReadVector4FromStream(&stream, (float*)&hi);
    ReadVector4FromStream(&stream, (float*)&lo);
    Gff4::FlatRef* flat = (Gff4::FlatRef*)ref;
    flat->SetVector4Field(flat->GetTemplateView(&tmp)->FindFieldById(0x17a6), (float*)&hi);
    flat->SetVector4Field(flat->GetTemplateView(&tmp)->FindFieldById(0x17a7), (float*)&lo);
}
