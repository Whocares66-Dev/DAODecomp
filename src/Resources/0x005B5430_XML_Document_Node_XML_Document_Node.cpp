#define wstring wstring_real
#include <vector>
#include <utility>
#undef wstring
namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}
#include <utility>

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
};
}

class XML_Document_Node : public XMLParser3000::XMLNodeBuilder {
public:
    int unk4, unk8, unkC;
    std::wstring XML_Document_Node_data;  // at +0x10
    std::vector<std::pair<std::wstring, std::wstring> > attributes;  // +0x2c
    std::vector<XMLParser3000::XMLNodeBuilder*> children;            // +0x3c
    std::wstring text;                    // at +0x4c
    virtual ~XML_Document_Node();
};

// FUNCTION: 0x005B5430
XML_Document_Node::~XML_Document_Node()
{
    for (std::vector<XMLParser3000::XMLNodeBuilder*>::iterator it = children.begin(); it != children.end(); ++it)
        delete *it;
}
