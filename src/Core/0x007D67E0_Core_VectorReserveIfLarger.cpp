#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)
namespace EC {
namespace Cutscene {
namespace Actor {

}
}
}

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    void FUN_007D56B0(unsigned int n);
    template<class T> void VectorReserveIfLarger(unsigned int size);
};

// FUNCTION: 0x007D67E0
template<class T> void Core::VectorReserveIfLarger(unsigned int size)
{
    int count;
    if (this->begin == 0) {
        count = 0;
    } else {
        count = (this->end - this->begin) / (int)sizeof(T);
    }
    if (size > (unsigned int)count) {
        this->FUN_007D56B0(size);
    }
}

template void Core::VectorReserveIfLarger<EC::Cutscene::Actor::ClipRecord>(unsigned int);
