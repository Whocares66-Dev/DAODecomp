namespace std {
class wstring {
public:
    int pad[7];
};

template<class A, class B>
class pair {
public:
    A first;
    B second;
    pair(const A& a, const B& b);
    ~pair();
};

template<class T>
class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

class XML_Document_Node {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    std::wstring XML_Document_Node_data;  // at +0x10
    std::vector<std::pair<std::wstring, std::wstring> > attributes;  // at +0x2c
    void AddAttribute(const void* name, const void* value);
};

// FUNCTION: 0x005B5B10
void XML_Document_Node::AddAttribute(const void* name, const void* value)
{
    attributes.push_back(std::pair<std::wstring, std::wstring>(*(const std::wstring*)name, *(const std::wstring*)value));
}
