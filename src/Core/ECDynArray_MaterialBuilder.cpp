#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

namespace Graphics
{
class MaterialBuilderTemp;

}

// FUNCTION: 0x0050AD70 ECBase::ECDynArray<Graphics::MaterialBuilderTemp* >::At
template void *ECBase::ECDynArray<Graphics::MaterialBuilderTemp *>::At(unsigned int);

// FUNCTION: 0x0050B5A0 ECBase::ECDynArray<Graphics::MaterialBuilderTemp* >::Back
template Graphics::MaterialBuilderTemp *&ECBase::ECDynArray<Graphics::MaterialBuilderTemp *>::Back();
