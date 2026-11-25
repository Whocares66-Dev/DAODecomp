#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
struct LockerDownloadRequest {
    int pad[18];
};

}

// FUNCTION: 0x00491DE0 ECBase::ECDynArray<ECBase::LockerDownloadRequest>::At
template void* ECBase::ECDynArray<ECBase::LockerDownloadRequest>::At(unsigned int n);
