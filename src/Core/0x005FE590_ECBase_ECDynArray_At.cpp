#include "ECBase/ECDynArray.h"
namespace CSAreaList {
struct Entry {
    int pad[0x12];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();



// FUNCTION: 0x005FE590 ECBase::ECDynArray<CSAreaList::Entry>::At
template void* ECBase::ECDynArray<CSAreaList::Entry>::At(unsigned int n);
