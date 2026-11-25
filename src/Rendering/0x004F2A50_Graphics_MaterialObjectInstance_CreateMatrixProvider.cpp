#include "Graphics/MaterialObjectInstance.h"
#include "Math/Matrix4x4f.h"

// FUNCTION: 0x004F2A50
void* Graphics::MaterialObjectInstance::CreateMatrixProvider(void* value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByReference<Math::Matrix4x4f> >(value);
    return new ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByValue<Math::Matrix4x4f> >(value);
}
