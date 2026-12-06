// The original translation unit of the object 0x004F25B0..0x004F26B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialStateOverride.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"

// FUNCTION: 0x004F25A0
void Graphics::MaterialStateOverride::SetInstance(MaterialObjectInstance *owner)
{
    instance = owner;
}

// FUNCTION: 0x004F25B0
unsigned char Graphics::MaterialStateOverride::IsIdle()
{
    return mode == 6;
}

// FUNCTION: 0x004F25C0 Graphics::MaterialObjectInstance::IParameterValueProvider<Math::VectorUA4f>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<Math::VectorUA4f>::~IParameterValueProvider();

// FUNCTION: 0x004F25D0 Graphics::MaterialObjectInstance::IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<
    ECBase::ECDynArray<Math::VectorUA4f> >::~IParameterValueProvider();
