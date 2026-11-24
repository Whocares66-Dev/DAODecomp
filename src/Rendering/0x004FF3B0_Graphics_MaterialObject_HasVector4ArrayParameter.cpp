#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004FF3B0
bool Graphics::MaterialObject::HasVector4ArrayParameter(void* name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return vector4ArrayDefaults.Find(id).valid;
}
