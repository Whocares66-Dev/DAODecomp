namespace std {
template<class T> struct list {
    ~list() throw();
};
struct wstring {
    ~wstring();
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

namespace Renderer {

class SQProgramBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~SQProgramBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
private:
    char pad0[0x14 - 4];
    std::list<int> items;     // +0x14
    char pad1[0x24 - 0x14 - sizeof(std::list<int>)];
    std::wstring text;        // +0x24
};

}

// FUNCTION: 0x00472A00
Renderer::SQProgramBuilderXML2::~SQProgramBuilderXML2()
{
}
