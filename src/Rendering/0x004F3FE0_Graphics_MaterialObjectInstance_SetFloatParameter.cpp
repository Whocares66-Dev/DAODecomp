#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004F3FE0
void Graphics::MaterialObjectInstance::SetFloatParameter(void* name, float* value, bool byReference)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void*>::Tree& m = floatProviders.entries;
    if (m.find(id) != m.end()) {
        static_cast<IParameterValueProvider<float>*>(m[id])->Set(value);
        return;
    }
    void* p;
    if (byReference)
        p = new ParameterValueProvider<float, ParameterAccessByReference<float> >(value);
    else
        p = new ParameterValueProvider<float, ParameterAccessByValue<float> >(value);
    m[id] = p;
}
