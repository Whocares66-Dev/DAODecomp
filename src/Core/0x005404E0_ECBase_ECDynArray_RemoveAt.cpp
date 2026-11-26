#include "GraphicsStructures/ObjectNodeEmitter.h"
#include <string.h>

namespace ECBase {
struct Element80 {
    int pad[20];
};

template<class T> class ECDynArray80 {
public:
    void* At(unsigned int i);
    int unk0;
    int unk4;
};
}

namespace GraphicsStructures {
template<class T> class Array {
public:
    void SetSize(unsigned int n);
    int unk0;
    int unk4;
};
}

// FUNCTION: 0x005404E0
void GraphicsStructures::ObjectNodeEmitter::RemoveAt(unsigned int index, GraphicsStructures::Array<GraphicsStructures::Splat>* array)
{
    ECBase::ECDynArray80<ECBase::Element80>* a = reinterpret_cast<ECBase::ECDynArray80<ECBase::Element80>*>(array);
    unsigned int n = a->unk4 - 1;
    if (index != n) {
        memmove(a->At(index), a->At(index + 1), (a->unk4 - index) * 0x50 - 0x50);
    }
    reinterpret_cast<GraphicsStructures::Array<int>*>(a)->SetSize(n);
}
