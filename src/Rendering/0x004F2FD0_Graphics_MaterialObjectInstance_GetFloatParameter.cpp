#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004F2FD0
float* Graphics::MaterialObjectInstance::GetFloatParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (floatProviders.entries.find(id) != floatProviders.entries.end())
        return (float*)static_cast<IParameterValueProvider<float>*>(floatProviders.FindValue(id))->Get();
    return 0;
}
