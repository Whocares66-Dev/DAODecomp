#include "ECBase/ECDynArray.h"
struct OnlineRec24 { int pad[9]; };
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> T ECDynArray<T>::s_default;
}
// FUNCTION: 0x004780F0
void* ECBase::ECDynArray<OnlineRec24>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}
