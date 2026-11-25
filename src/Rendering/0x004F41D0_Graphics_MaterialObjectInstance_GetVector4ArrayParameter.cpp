#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"

namespace Math { class VectorUA4f; }

// FUNCTION: 0x004F41D0
void* Graphics::MaterialObjectInstance::GetVector4ArrayParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void*>::Tree& m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end())
        return static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> >*>(m[id])->Get();
    return 0;
}
