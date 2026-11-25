#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"

// 0x004F28E0, out of line in the exe
template<> Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider(const void* src);

// FUNCTION: 0x004F29B0
void* __stdcall Graphics::MaterialObjectInstance::CreateVector4Provider(void* value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Math::VectorUA4f, ParameterAccessByReference<Math::VectorUA4f> >(value);
    return new ParameterValueProvider<Math::VectorUA4f, ParameterAccessByValue<Math::VectorUA4f> >(value);
}
