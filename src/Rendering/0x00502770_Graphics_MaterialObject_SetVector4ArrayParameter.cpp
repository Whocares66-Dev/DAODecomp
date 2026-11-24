#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x00502770
void Graphics::MaterialObject::SetVector4ArrayParameter(void* name, void* array)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    vector4ArrayDefaults.entries[(unsigned int&)name] = *(ECBase::ECDynArray<Math::Float4>*)array;
}
