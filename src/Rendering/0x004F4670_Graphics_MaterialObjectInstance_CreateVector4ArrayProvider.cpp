#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"

typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;
// 0x004F3C80, out of line in the exe
template<> Graphics::MaterialObjectInstance::ParameterValueProvider<Vector4Array, Graphics::MaterialObjectInstance::ParameterAccessByValue<Vector4Array> >::ParameterValueProvider(const void* src);

// FUNCTION: 0x004F4670
void* __stdcall Graphics::MaterialObjectInstance::CreateVector4ArrayProvider(void* value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Vector4Array, ParameterAccessByReference<Vector4Array> >(value);
    return new ParameterValueProvider<Vector4Array, ParameterAccessByValue<Vector4Array> >(value);
}
