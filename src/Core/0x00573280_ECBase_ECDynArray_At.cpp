#include "ECBase/ECDynArray.h"
namespace Renderer {
struct LightState;
}

extern "C" void __cdecl _invalid_parameter_noinfo();



// FUNCTION: 0x00573280 ECBase::ECDynArray<Renderer::LightState*>::At
template void* ECBase::ECDynArray<Renderer::LightState*>::At(unsigned int n);
