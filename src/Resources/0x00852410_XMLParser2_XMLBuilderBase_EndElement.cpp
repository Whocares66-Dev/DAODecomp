// Candidate for 0x00852410 XMLParser2::XMLBuilderBase::EndElement.

namespace std {
class wstring {
public:
    wstring(const unsigned short* s);
    ~wstring();
    int unk[7];
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};

class XMLBuilderBase : public IBuilder {
public:
    virtual void vf10();
    virtual void vf14(const std::wstring& name);
    virtual void vf18();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
};
}

// FUNCTION: 0x00852410
void XMLParser2::XMLBuilderBase::EndElement(unsigned short* name)
{
    vf14(std::wstring(name));
}
