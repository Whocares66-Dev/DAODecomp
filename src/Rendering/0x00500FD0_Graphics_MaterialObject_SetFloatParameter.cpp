#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x00500FD0
void Graphics::MaterialObject::SetFloatParameter(void* name, float value)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    floatDefaults.entries[(unsigned int&)name] = value;
}
