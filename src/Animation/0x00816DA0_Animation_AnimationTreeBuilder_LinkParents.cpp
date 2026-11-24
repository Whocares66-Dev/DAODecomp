extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "XMLParser2/XMLBuilderBase.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Animation {

class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct Node {
        ECBase::ECString name;     // +0x00
        ECBase::ECString text;     // +0x1c
        float unk38;           // +0x38
        int unk3C;             // +0x3c
        int unk40;             // +0x40
        int unk44;             // +0x44
        int unk48;             // +0x48
    };
    struct NodeVector {
        int unk00;             // +0x00
        Node* begin;           // +0x04
        Node* end;             // +0x08
        int unk0C;             // +0x0c
        static Node s_default;
        __forceinline unsigned size() const { return begin == 0 ? 0 : (unsigned)(end - begin); }
        __forceinline Node& operator[](unsigned n) {
            if (!(n < size())) _invalid_parameter_noinfo();
            return begin[n];
        }
        __forceinline Node& At(unsigned n) {
            if (n < size()) return (*this)[n];
            return s_default;
        }
    };
    void LinkParents();
    __forceinline unsigned Count() { return nodesA.size(); }
    __forceinline Node& At(unsigned i) { return nodesA.At(i); }
private:
    NodeVector nodesA;         // +0x08
};

// FUNCTION: 0x00816DA0
void AnimationTreeBuilder::LinkParents() {
    for (int i = 0; (unsigned)i < Count(); ++i) {
        for (int j = 0; (unsigned)j < (unsigned)At(i).unk44; ++j) {
            At(At(i).unk40 + j).unk48 = i;
        }
    }
}

}
