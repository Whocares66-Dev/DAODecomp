#include <wchar.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "XMLParser2/XMLBuilderBase.h"
namespace std {
template<class T> struct vector {
    void resize(unsigned int n);
    __forceinline unsigned int size() const { if (!first) return 0; else return last-first; }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}
namespace ECBase { template<class T> class ECDynArray { public: T* Back(); }; }
namespace Animation {
class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct Node {
        Node(); Node(const Node&); ~Node();
        ECBase::ECString name, text;
        float unk38;
        int unk3C, unk40, unk44, unk48;
    };
    struct NodeVector {
        Node* At(unsigned int i);
        Node* Back();
        void PushBack(const Node& node);
        void Resize(unsigned int n);
        __forceinline unsigned int size() const { if (!first) return 0; else return last-first; }
        static Node s_default;
        int unk0;
        Node* first;
        Node* last;
        Node* end;
    };
    virtual ~AnimationTreeBuilder();
    virtual void EndElement(unsigned short* name);
private:
    NodeVector nodesA, nodesB;
    std::vector<unsigned int> ids;
    int textPad[7];
    int unk54;
};
}
// FUNCTION: 0x00817CA0
void Animation::AnimationTreeBuilder::EndElement(unsigned short* name)
{
    AnimationTreeBuilder* volatile self = this;
    if (wcscmp((const wchar_t*)name, L"ModelAnimationTree") != 0) {
        if (wcscmp((const wchar_t*)name, L"AnimationTree") == 0) {
            nodesA.PushBack(*nodesB.Back());
            nodesB.Resize(0);
        } else {
            if (wcscmp((const wchar_t*)name, L"AnimationNode") == 0) {
                unsigned int i = *((ECBase::ECDynArray<unsigned int>*)&ids)->Back();
                ids.resize(ids.size() - 1);
                NodeVector* a = &nodesA;
                unsigned int m = a->size();
                NodeVector* b = &self->nodesB;
                b->At(i)->unk40 = m;
                while (b->size() - 1 > i) {
                    a->PushBack(*b->Back());
                    b->Resize(b->size() - 1);
                    Node* node;
                    if (i < b->size()) { _ReadWriteBarrier(); node = &b->first[i]; }
                    else node = &NodeVector::s_default;
                    ++node->unk44;
                }
                if (b->At(i)->unk44 == 0) b->At(i)->unk40 = 0;
            }
            return;
        }
    }
    unk54 = 0;
}


