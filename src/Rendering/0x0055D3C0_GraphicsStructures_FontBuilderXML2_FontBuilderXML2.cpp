// Candidate for 0x0055D3C0 GraphicsStructures::FontBuilderXML2::~FontBuilderXML2.

namespace std {
template<class T> struct vector {
    void* first; void* last; void* end; void* alloc;
    void _Tidy();
    ~vector();
};
class wstring {
public:
    ~wstring();
};
}

namespace ECMemory {
void operator_delete(void* p) throw();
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

namespace GraphicsStructures {
class FontBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~FontBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
    virtual void ReadAttributes(const wchar_t** attrs);
    virtual void* TakeResult();
    void* unk4;
    std::vector<std::wstring> items;
    int pad18[(0x81c - 0x18) / 4];
    wchar_t* unk81C;
};
}

// FUNCTION: 0x0055D3C0
GraphicsStructures::FontBuilderXML2::~FontBuilderXML2()
{
    ECMemory::operator_delete(unk81C);
}


