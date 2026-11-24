#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004FF3F0
bool Graphics::MaterialObject::HasFloatParameter(void* name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return floatDefaults.TryFind(id).valid;
}
