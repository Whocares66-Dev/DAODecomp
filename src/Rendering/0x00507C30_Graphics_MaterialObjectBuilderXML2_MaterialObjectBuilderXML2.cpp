namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};

template<class T>
class vector {
public:
    T* first; T* last; T* end;
    ~vector();
};

template<>
class vector<void*> {
public:
    void** first; void** last; void** end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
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
}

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
    int pad14[6];
    std::wstring s2c;
    std::wstring s48;
    std::wstring s64;
    int pad80[16];
    std::vector<void*> v0c0;
};
}

// FUNCTION: 0x00507C30
Graphics::MaterialObjectBuilderXML2::~MaterialObjectBuilderXML2()
{
}
