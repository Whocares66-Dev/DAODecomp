namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
template <class T>
struct vector {
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
template <>
struct vector<void*> {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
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
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
};
}

namespace Animation {
class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct Node {
        Node();
        Node(const Node& other);
        ~Node();
        int pad[0x13];
    };
    virtual ~AnimationTreeBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
private:
    int unk04;                 // +0x04
    std::vector<Node> nodesA;  // +0x08
    std::vector<Node> nodesB;  // +0x18
    std::vector<void*> ptrs;   // +0x28
    std::wstring text;         // +0x38
};

// FUNCTION: 0x008176F0
AnimationTreeBuilder::~AnimationTreeBuilder() {
}
}
