#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x00501010
void Graphics::MaterialObject::SetSoundTypeParameter(void* name, unsigned int value)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    soundTypeDefaults.entries[(unsigned int&)name] = value;
}
