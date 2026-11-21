namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wstring&);
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    void* operator[](void* key);
    char buf[0x60];
};
}

namespace Online {
class NameValueMap : public stdext::hash_map<std::wstring, std::wstring> {
public:
    NameValueMap(std::wstring);
};
}

namespace XMLParser2 {
class XMLAttributes : public Online::NameValueMap {
public:
    __forceinline XMLAttributes() : Online::NameValueMap(std::wstring()) {}
    ~XMLAttributes();
};

class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void Characters(const wchar_t* text, int count) = 0;
};

class XMLBuilderBase : public IBuilder {
public:
    virtual void vf10(void* a, void* b);
    virtual void vf14();
    virtual void vf18();
    virtual void StartElement(void* name, void* attributes);
    virtual void EndElement(void* name);
    virtual void Characters(void* text, int length);
};
}

// FUNCTION: 0x008525E0
void XMLParser2::XMLBuilderBase::StartElement(void* name, void* attributes)
{
    XMLAttributes map;
    unsigned short** attrs = (unsigned short**)attributes;
    for (int i = 0; attrs[i] != 0; i += 2) {
        std::wstring key((const wchar_t*)attrs[i]);
        ECBase::ECString* v = (ECBase::ECString*)map.operator[](&key);
        v->Assign((const wchar_t*)attrs[i + 1]);
    }
    this->vf10(&std::wstring((const wchar_t*)name), &map);
}
