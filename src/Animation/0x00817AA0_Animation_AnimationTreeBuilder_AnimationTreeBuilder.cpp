#include <vector>
#include "ECBase/ECDynArray.h"
#include "XMLParser2/XMLBuilderBase.h"  // verified class header (tools/adopt.py)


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
    AnimationTreeBuilder(XMLParser2::IXMLParser* parser);
    virtual ~AnimationTreeBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
private:
    NodeVector nodesA;         // +0x08
    NodeVector nodesB;         // +0x18
    ECBase::ECDynArray<void*> ptrs;   // +0x28
    ECBase::ECString text;         // +0x38
    int unk54;                 // +0x54
};
}

// FUNCTION: 0x00817AA0
Animation::AnimationTreeBuilder::AnimationTreeBuilder(XMLParser2::IXMLParser* parser)
    : XMLParser2::XMLBuilderBase(parser), nodesA(0), nodesB(0), ptrs(0) {
    unk54 = 1;
}
