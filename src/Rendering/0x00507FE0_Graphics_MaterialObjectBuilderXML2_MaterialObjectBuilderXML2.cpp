namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};

template<class T>
class vector {
public:
    T* first; T* last; T* end;
    vector(unsigned int count = 0);
    ~vector();
};
}

namespace Math {
class Vector4f {
public:
    float v[4];
};
}

namespace Graphics {
class MaterialObject {
public:
    void* GetResourceContext();
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(const wchar_t* name, const wchar_t** attrs) = 0;
    virtual void EndElement(const wchar_t* name) = 0;
    virtual void CharacterData(const wchar_t *text, int count) = 0;
};

class XMLBuilderBase {
public:
    static void __cdecl StartElementCallback(void* ud, const wchar_t* name, const wchar_t** attrs);
    static void __cdecl EndElementCallback(void* ud, const wchar_t* name);
    static void __cdecl CharacterDataCallback(void* ud, const wchar_t* text, int len);
};
}

class XmlSource {
public:
    virtual void* vf0();
    virtual void* vf4();
    virtual void* GetParser();
};

void __cdecl XML_SetUserData(void* parser, void* userData);
void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
void __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);
bool __cdecl XML_ParserReset(void* parser, void* encodingName);

namespace Graphics {
class MaterialObjectBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual void* TakeMaterialObject();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual ~MaterialObjectBuilderXML2();
    virtual void StartElement(const wchar_t* name, const wchar_t** attributes);
    virtual void EndElement(const wchar_t* name);
    virtual void CharacterData(const wchar_t *text, int count);
    void* materialObject;
    std::vector<std::wstring> v08;
    int pad14;
    unsigned char f18;
    unsigned char pad19[3];
    void* device1c;
    unsigned char f20, f21, f22;
    unsigned char pad23;
    unsigned char f24, f25, f26, f27, f28;
    unsigned char pad29, pad2a, pad2b;
    std::wstring s2c;
    std::wstring s48;
    std::wstring s64;
    int pad80[16];
    std::vector<Math::Vector4f> v0c0;
    int padCC[(0xe4 - 0xcc) / 4];
    int fE4;
    void* parserHandle;
    unsigned char fEC;
    MaterialObjectBuilderXML2(void* parser, void* materialObject);
};
}

// FUNCTION: 0x00507FE0
Graphics::MaterialObjectBuilderXML2::MaterialObjectBuilderXML2(void* parser, void* mo)
{
    this->fEC = 0;
    void* ctx;
    if (mo == 0) {
        ctx = 0;
    } else {
        ctx = ((Graphics::MaterialObject*)mo)->GetResourceContext();
    }
    this->device1c = ctx;
    this->materialObject = mo;
    this->f20 = 0;
    this->f21 = 0;
    this->f22 = 0;
    this->f24 = 0;
    this->f25 = 0;
    this->f26 = 0;
    this->f18 = 0;
    this->f27 = 1;
    this->f28 = 0;
    this->fE4 = 0;
    if (parser != 0) {
        void* p = ((XmlSource*)parser)->GetParser();
        this->parserHandle = p;
        XML_ParserReset(this->parserHandle, 0);
        XML_SetUserData(this->parserHandle, this);
        XML_SetElementHandler(this->parserHandle,
            (void*)XMLParser2::XMLBuilderBase::StartElementCallback,
            (void*)XMLParser2::XMLBuilderBase::EndElementCallback);
        XML_SetCharacterDataHandler(this->parserHandle,
            (void*)XMLParser2::XMLBuilderBase::CharacterDataCallback);
    } else {
        this->parserHandle = 0;
    }
}
