namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase { struct ECString : std::wstring { ECString(const wchar_t* s) : std::wstring(s) {} }; }
extern ECBase::ECString g_emptyString;

class String {
public:
    float WideToFloat();
};

__forceinline const std::wstring& StrRef(const std::wstring& v) { return v; }
class XML_Document_Node {
public:
    void* GetAttribute(const std::wstring& name, const std::wstring& defaultValue);
};

namespace Math {
float __cdecl CapsuleVolume(float length, float radius);
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    TemplateView* GetTemplateView(void* out);
    void SetFloatField(void* field, const float* v);
};
}

__forceinline void SetShapeFloat(Gff4::FlatRef* ref, unsigned id, float value) { int tmp[4]; ref->SetFloatField(ref->GetTemplateView(tmp)->FindFieldById(id), &value); }

namespace GraphicsStructures {
class GraphicsStructures {
public:
    char pad0[0xbc];
    float volume;
    void ReadXMLShapeCapsule(void* xmlNode, void* flatRef);
};
}

// FUNCTION: 0x00599130
void GraphicsStructures::GraphicsStructures::ReadXMLShapeCapsule(void* xmlNode, void* flatRef)
{
    SetShapeFloat((Gff4::FlatRef*)flatRef, 0x17b8, ((String*)((XML_Document_Node*)xmlNode)->GetAttribute(StrRef(ECBase::ECString(L"Radius")), g_emptyString))->WideToFloat());
    SetShapeFloat((Gff4::FlatRef*)flatRef, 0x17b9, ((String*)((XML_Document_Node*)xmlNode)->GetAttribute(StrRef(ECBase::ECString(L"Height")), g_emptyString))->WideToFloat());
    volume = Math::CapsuleVolume(
        ((String*)((XML_Document_Node*)xmlNode)->GetAttribute(StrRef(ECBase::ECString(L"Height")), g_emptyString))->WideToFloat(),
        ((String*)((XML_Document_Node*)xmlNode)->GetAttribute(StrRef(ECBase::ECString(L"Radius")), g_emptyString))->WideToFloat());
}



