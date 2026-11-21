#include <windows.h>

#include "XMLParser2/XMLBuilderBase.h"

namespace std { template<class T> class vector { public: int pad; T* first; T* last; T* end; void push_back(const T&); }; }
namespace Animation {

class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct Node {
        Node();
        Node(const Node& other);
        ~Node();
        int pad[0x13];
    };
    struct NodeVector {
        NodeVector(unsigned int n);
        ~NodeVector();
        void Resize(unsigned int n);
        Node* Back();
        int pad;
        Node* first;
        Node* last;
        Node* end;
    };

    virtual ~AnimationTreeBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    void ParseAttributes(unsigned short** attrs);

private:
    NodeVector nodesA;
    NodeVector nodesB;
    std::vector<void*> ptrs;
    int textPad[7];
    int unk54;
};

}

#include <wchar.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)


// FUNCTION: 0x00817B40
void Animation::AnimationTreeBuilder::StartElement(unsigned short* name, unsigned short** attrs)
{
    if (wcscmp((const wchar_t*)name, L"ModelAnimationTree") == 0) {
        unk54 = 2;
        goto parse;
    }
    if (wcscmp((const wchar_t*)name, L"AnimationTree") == 0) {
        unk54 = 3;
        goto parse;
    }
    if (wcscmp((const wchar_t*)name, L"AnimationNode") == 0) {
        NodeVector& nodes = nodesB;
        unk54 = 4;
        int count = nodes.first == 0 ? 0 : (int)(nodes.last - nodes.first);
        void* idx = (void*)count;
        _ReadWriteBarrier();
        ptrs.push_back(idx);
        int count2 = nodes.first == 0 ? 0 : (int)(nodes.last - nodes.first);
        nodes.Resize(count2 + 1);
        Node* back = nodes.Back();
        *(int*)((char*)back + 0x48) = -1;
    }
parse:
    ParseAttributes(attrs);
}



