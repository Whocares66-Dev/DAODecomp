namespace std {
struct wstring {
    wstring(const wchar_t* text, int count);
    wstring(const wstring& other);
    int pad[7];
};
template <class C> struct char_traits {};
template <class C> struct allocator {};
class ios_base {
public:
    ~ios_base();
};
template <class C, class T, class A>
class basic_stringstream : public ios_base {
public:
    basic_stringstream();
    void* ResetWideStringStream(wstring s);
    int pad[0x22];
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

class XMLBuilderBase : public IBuilder {
public:
    XMLBuilderBase(void* parser);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void* a);
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
    void Characters(void* text, int length);
};
}

// FUNCTION: 0x00852530
void XMLParser2::XMLBuilderBase::Characters(void* text, int length) {
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
    ss.ResetWideStringStream(std::wstring((const wchar_t*)text, length));
    this->vf18(&ss);
}
