#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"

// FUNCTION: 0x004F2510
unsigned long long Graphics::MaterialObjectInstance::GetCategories()
{
    if (this->semantic != 0)
        return this->semantic->GetCategories();
    return 0;
}
