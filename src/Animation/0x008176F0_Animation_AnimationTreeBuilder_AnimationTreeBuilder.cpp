#include <vector>
#include "XMLParser2/XMLBuilderBase.h"
#include "XMLParser2/IBuilder.h"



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
    std::vector<Node> nodesA;  // +0x08
    std::vector<Node> nodesB;  // +0x18
    std::vector<void*> ptrs;   // +0x28
    ECBase::ECString text;         // +0x38
};

}
template<> __declspec(noinline) void std::vector<void*>::_Tidy() throw();
template<> std::vector<Animation::AnimationTreeBuilder::Node>::~vector();
// FUNCTION: 0x008176F0
Animation::AnimationTreeBuilder::~AnimationTreeBuilder() {
}
