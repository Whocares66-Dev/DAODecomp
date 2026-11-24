#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004FF430
bool Graphics::MaterialObject::HasMatrixParameter(void* name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return matrixDefaults.TryFind(id).valid;
}
