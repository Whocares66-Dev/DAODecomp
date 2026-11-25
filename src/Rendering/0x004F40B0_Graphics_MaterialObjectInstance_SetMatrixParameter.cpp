#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"

namespace Math { struct Matrix4x4f; }

// FUNCTION: 0x004F40B0
void Graphics::MaterialObjectInstance::SetMatrixParameter(void* name, const void* value, bool byReference)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void*>::Tree& m = matrixProviders.entries;
    if (m.find(id) != m.end()) {
        static_cast<IParameterValueProvider<Math::Matrix4x4f>*>(m[id])->Set((const Math::Matrix4x4f*)value);
        return;
    }
    void* provider = CreateMatrixProvider(const_cast<void*>(value), byReference);
    m[id] = provider;
}
