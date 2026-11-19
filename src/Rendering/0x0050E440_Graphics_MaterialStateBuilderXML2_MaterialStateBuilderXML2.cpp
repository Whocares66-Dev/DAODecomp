// Candidate for 0x0050E440 Graphics::MaterialStateBuilderXML2::~MaterialStateBuilderXML2

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
class vector {
public:
    T* first; T* last; T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    int pad[2];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}

namespace Graphics {
class MaterialStateBuilderXML2 : public XMLParser2::IBuilder {
public:
    Multithreading::SynchSafePointer<int> synch;
    std::vector<std::wstring> lists;
    int pad18[3];
    std::wstring s24;
    std::wstring s40;
    std::wstring s5c;
    std::wstring s78;
    std::wstring s94;
    virtual void ReadAttributes();
    virtual void TakeResult();
    virtual ~MaterialStateBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
};
}

// FUNCTION: 0x0050E440
Graphics::MaterialStateBuilderXML2::~MaterialStateBuilderXML2()
{
}
