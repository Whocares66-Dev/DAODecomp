// The original translation unit of the object 0x004F25B0..0x004F26B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/MaterialState.h"
#include "Graphics/MaterialStateOverride.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"

// From src/Rendering/0x004F25B0_Graphics_MaterialStateOverride_IsIdle.cpp

// FUNCTION: 0x004F25B0
unsigned char Graphics::MaterialStateOverride::IsIdle()
{
    return mode == 6;
}

// FUNCTION: 0x004F25D0 Graphics::MaterialObjectInstance::IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<
    ECBase::ECDynArray<Math::VectorUA4f> >::~IParameterValueProvider();
