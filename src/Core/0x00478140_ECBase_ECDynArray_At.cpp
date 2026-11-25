#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
struct AddInItem {
    int pad[0x74];
};

}

// FUNCTION: 0x00478140 ECBase::ECDynArray<ECBase::AddInItem>::At
template void* ECBase::ECDynArray<ECBase::AddInItem>::At(unsigned int n);
