#include "AddInItem.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

namespace std {
template<> struct vector<AddInItem> {
    int pad[3];
    void erase(void* outIter, void* firstContainer, void* firstPtr, void* lastContainer, void* lastPtr);
};
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    void RemoveAt(unsigned int index);
    void erase(void* outIter, void* firstContainer, void* firstPtr, void* lastContainer, void* lastPtr);
    int pad0;
    unsigned int unk4;
    unsigned int unk8;
};
}

// FUNCTION: 0x004A25B0
void ECBase::ECDynArray<AddInItem>::RemoveAt(unsigned int index)
{
    struct Frame {
        volatile unsigned int self;
        volatile unsigned int s4;
        void* outIter;
        volatile unsigned int sc;
    } fr;
    unsigned int uVar1 = unk4;
    if (uVar1 != 0 && index < (unsigned int)((int)(unk8 - uVar1) / 0x1d0)) {
        if (uVar1 > unk8) {
            _invalid_parameter_noinfo();
        }
        fr.s4 = uVar1;
        uVar1 = uVar1 + index * 0x1d0;
        if (uVar1 > unk8 || uVar1 < unk4) {
            _invalid_parameter_noinfo();
        }
        unsigned int lastPtr = uVar1 + 0x1d0;
        fr.self = (unsigned int)this;
        fr.s4 = uVar1;
        if (lastPtr > unk8 || lastPtr < unk4) {
            _invalid_parameter_noinfo();
        }
        uVar1 = unk4;
        if (uVar1 > unk8) {
            _invalid_parameter_noinfo();
        }
        fr.sc = uVar1;
        unsigned int firstPtr = uVar1 + index * 0x1d0;
        if (firstPtr > unk8 || firstPtr < unk4) {
            _invalid_parameter_noinfo();
        }
        void* lastCont = (void*)fr.self;
        void** pOut = &fr.outIter;
        ((std::vector<AddInItem>*)this)->erase(pOut, this, (void*)firstPtr, lastCont, (void*)lastPtr);
    }
}
