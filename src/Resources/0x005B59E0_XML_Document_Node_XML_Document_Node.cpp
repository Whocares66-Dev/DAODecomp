namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};

template<class T>
class vector {
public:
    vector() : first(0), last(0), end(0) {}
    ~vector() { _Tidy(); }
    void _Tidy();
    T* first;
    T* last;
    T* end;
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    int pad[3];
};
}

class XML_Document_Node : public XMLParser3000::XMLNodeBuilder {
public:
    XML_Document_Node();
    virtual ~XML_Document_Node();
    virtual void ReadAttributes(void* attributeList);
    virtual void* StartChildElement(const wchar_t* name, void* attributeList);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    virtual void AppendText(const wchar_t* text, unsigned int length);
    std::wstring XML_Document_Node_data;   // +0x10
    int pad2C;
    std::vector<unsigned int> childrenA;   // +0x30
    int unk3C;
    std::vector<unsigned int> childrenB;   // +0x40
    std::wstring name;                     // +0x4c
};

// FUNCTION: 0x005B59E0
XML_Document_Node::XML_Document_Node()
{
}
