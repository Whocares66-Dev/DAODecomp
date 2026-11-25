#include "ECBase/ECDynArray.h"
namespace GUI {
namespace HeadPreset {
struct ModelWeight {
    int pad[3];
};
}
}

extern "C" void __cdecl _invalid_parameter_noinfo();



// FUNCTION: 0x007B2780 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At
template void* ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At(unsigned int n);
