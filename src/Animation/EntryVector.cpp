#include "Animation/ModelAnimationTree/EntryVector.h"
#include "ECBase/ECDynArray.h"

namespace Animation {
namespace ModelAnimationTree {

// From src/Animation/0x008143F0_Animation_ModelAnimationTree_EntryVector_Back.cpp
// FUNCTION: 0x008143F0
Entry* EntryVector::Back()
{
    if (!empty()) {
        return &*(end() - 1);
    }
    return &ECBase::ECDynArray<Entry>::s_default;
}

// From src/Animation/0x00814FF0_Animation_ModelAnimationTree_EntryVector_EntryVector.cpp
// FUNCTION: 0x00814FF0
EntryVector::EntryVector(unsigned int n)
{
    unsigned int count = 0;
    if (n > count) {
        resize(n, Entry(false, 1.0f));
    }
}

}
}
