namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
template <class T>
struct vector {
    vector(unsigned int n);
    void _Tidy();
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
    XMLBuilderBase(void* parser);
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
    struct NodeVector {
        NodeVector(unsigned int n);
        ~NodeVector();
        int pad[4];
    };
    struct Node {
        Node();
        Node(const Node& other);
        ~Node();
        int pad[0x13];
    };
    AnimationTreeBuilder(void* parser);
    virtual ~AnimationTreeBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
private:
    int unk04;                 // +0x04
    NodeVector nodesA;         // +0x08
    NodeVector nodesB;         // +0x18
    std::vector<void*> ptrs;   // +0x28
    std::wstring text;         // +0x38
    int unk54;                 // +0x54
};
}

// FUNCTION: 0x00817AA0
Animation::AnimationTreeBuilder::AnimationTreeBuilder(void* parser)
    : XMLParser2::XMLBuilderBase(parser), nodesA(0), nodesB(0), ptrs(0) {
    unk54 = 1;
}
