namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

extern std::wstring g_emptyString;

class ScriptBackend {
public:
    float ForScript_StringToFloat();
};

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    TemplateView* GetTemplateView(void* out);
    void SetFloatField(void* field, const float* v);
    void SetDword4Field(void* field, const unsigned int* v);
};
}

class XML_Document_Node {
public:
    std::wstring* GetAttribute(std::wstring* name, std::wstring* defaultValue);
};

class GraphicsStructures {
public:
    void ParseVector3Text(std::wstring* text, float* out);
    void ReadXMLAgeMapElement(XML_Document_Node* xmlNode, Gff4::FlatRef* flatRef);
};

struct __declspec(align(16)) Vec4f {
    float v[4];
};

// FUNCTION: 0x00598010
void GraphicsStructures::ReadXMLAgeMapElement(XML_Document_Node* xmlNode, Gff4::FlatRef* flatRef)
{
    Vec4f rgba;
    Vec4f colorBox;
    float copy[4];
    float* color = colorBox.v;
    color[0] = 0.0;
    color[1] = 0.0;
    color[2] = 0.0;
    {
        std::wstring name(L"Color");
        ParseVector3Text(xmlNode->GetAttribute(&name, &g_emptyString), color);
    }
    {
        std::wstring name(L"Alpha");
        rgba.v[0] = color[0];
        rgba.v[1] = color[1];
        rgba.v[2] = color[2];
        rgba.v[3] = ((ScriptBackend*)xmlNode->GetAttribute(&name, &g_emptyString))->ForScript_StringToFloat();
        copy[0] = rgba.v[0];
        copy[1] = rgba.v[1];
        copy[2] = rgba.v[2];
        copy[3] = rgba.v[3];
    }
    {
        std::wstring name(L"PercentLifeElapsed");
        int tmp[4];
        rgba.v[3] = ((ScriptBackend*)xmlNode->GetAttribute(&name, &g_emptyString))->ForScript_StringToFloat();
        flatRef->SetFloatField(flatRef->GetTemplateView(tmp)->FindFieldById(0x1798), &rgba.v[3]);
    }
    {
        std::wstring name(L"XScale");
        int tmp[4];
        rgba.v[3] = ((ScriptBackend*)xmlNode->GetAttribute(&name, &g_emptyString))->ForScript_StringToFloat();
        flatRef->SetFloatField(flatRef->GetTemplateView(tmp)->FindFieldById(0x1799), &rgba.v[3]);
    }
    {
        std::wstring name(L"YScale");
        int tmp[4];
        rgba.v[3] = ((ScriptBackend*)xmlNode->GetAttribute(&name, &g_emptyString))->ForScript_StringToFloat();
        flatRef->SetFloatField(flatRef->GetTemplateView(tmp)->FindFieldById(0x179a), &rgba.v[3]);
    }
    {
        int tmp[4];
        flatRef->SetDword4Field(flatRef->GetTemplateView(tmp)->FindFieldById(0x179b), (unsigned int*)copy);
    }
}
