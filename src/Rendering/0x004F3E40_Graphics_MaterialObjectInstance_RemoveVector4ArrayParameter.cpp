#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"
#include "Math/VectorUA4f.h"

// FUNCTION: 0x004F3E40
void Graphics::MaterialObjectInstance::RemoveVector4ArrayParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void*>::Tree& m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end()) {
        delete static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> >*>(m[id]);
        m.erase(id);
    }
}
