#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
struct Offer {
    int pad[0x5D];
};

}

// FUNCTION: 0x00498440
void* ECBase::ECDynArray<ECBase::Offer>::At(unsigned int index)
{
    if (index < size()) {
        return &ElementAt(index);
    }
    return &s_default;
}
