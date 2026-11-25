#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
struct Achievement {
    int pad[73];
};

}

// FUNCTION: 0x00478240 ECBase::ECDynArray<ECBase::Achievement>::At
template void* ECBase::ECDynArray<ECBase::Achievement>::At(unsigned int n);
