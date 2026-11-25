#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x004F2510
unsigned long long Graphics::MaterialObjectInstance::GetCategories()
{
    if (this->semantic != 0)
        return this->semantic->GetCategories();
    return 0;
}
