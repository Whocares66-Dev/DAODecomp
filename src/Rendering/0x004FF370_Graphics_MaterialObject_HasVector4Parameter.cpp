#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004FF370
bool Graphics::MaterialObject::HasVector4Parameter(void* name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return vector4Defaults.Find(id).valid;
}
