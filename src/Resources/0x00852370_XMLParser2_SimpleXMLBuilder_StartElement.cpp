// Candidate for 0x00852370 XMLParser2::SimpleXMLBuilder::StartElement.

namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
struct wstring {
    wstring(const unsigned short* text);
    ~wstring();
    int unk[7];
};
}

namespace XMLParser2 {
class XMLBuilderBase {
public:
    void StartElement(unsigned short* name, unsigned short** attributes);
};

class SimpleXMLBuilder : public XMLBuilderBase {
public:
    void StartElement(unsigned short* name, unsigned short** attributes);
    int pad0[9];
    std::vector<std::wstring> stack;
};
}

// FUNCTION: 0x00852370
void XMLParser2::SimpleXMLBuilder::StartElement(unsigned short* name, unsigned short** attributes)
{
    {
        std::wstring tmp(name);
        stack.push_back(tmp);
    }
    XMLBuilderBase::StartElement(name, attributes);
}
