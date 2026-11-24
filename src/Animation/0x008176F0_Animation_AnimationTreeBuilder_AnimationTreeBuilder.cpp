#include "XMLParser2/XMLBuilderBase.h"
// The standalone header describes a different version of the interface.
// Retain it under a distinct name without redeclaring the base's IBuilder.
#define IBuilder StandaloneIBuilder
#include "XMLParser2/IBuilder.h"
#undef IBuilder

namespace std {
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
    virtual void StartElement(void* name, void* attrs);
    virtual void EndElement(unsigned short* name);
    virtual void Characters(void* text, int count);
private:
    std::vector<Node> nodesA;  // +0x08
    std::vector<Node> nodesB;  // +0x18
    std::vector<void*> ptrs;   // +0x28
    ECBase::ECString text;         // +0x38
};

// FUNCTION: 0x008176F0
AnimationTreeBuilder::~AnimationTreeBuilder() {
}
}
