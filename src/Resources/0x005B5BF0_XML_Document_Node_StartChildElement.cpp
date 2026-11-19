namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    void operator=(const wstring& other);
};

template<class T> class vector {
public:
    int pad[5];
    void push_back(const void* v);
};
}

class XML_Document_Node {
public:
    virtual void* vf0();
    virtual void vf4(void* attributeList);
    int unk4;
    int unk8;
    int unkC;
    std::wstring XML_Document_Node_data;  // at +0x10
    int pad2C[4];
    std::vector<unsigned int> children;   // at +0x3c
    int pad50[6];
    XML_Document_Node();
    void* StartChildElement(wchar_t* name, void* attributeList);
};

// FUNCTION: 0x005B5BF0
void* XML_Document_Node::StartChildElement(wchar_t* name, void* attributeList)
{
    XML_Document_Node* child = new XML_Document_Node();
    {
        std::wstring tmp(name);
        child->XML_Document_Node_data = tmp;
    }
    name = (wchar_t*)child;
    if (child != 0) {
        children.push_back(&name);
    }
    child->vf4(attributeList);
    return child;
}
