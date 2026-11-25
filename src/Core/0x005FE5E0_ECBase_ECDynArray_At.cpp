#include <vector>
#include "ECBase/ECDynArray.h"
namespace CCModule { struct TagIndexEntry { int pad[0x22]; }; }
extern "C" void __cdecl _invalid_parameter_noinfo();


// FUNCTION: 0x005FE5E0 ECBase::ECDynArray<CCModule::TagIndexEntry>::At
template void* ECBase::ECDynArray<CCModule::TagIndexEntry>::At(unsigned int n);
