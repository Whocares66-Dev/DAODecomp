#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
namespace Graphics {


    class MaterialObjectInstance {
    public:
        char pad0[0xc];
        MaterialSemantic* semantic;
        unsigned long long GetCategories();
    };
}

// FUNCTION: 0x004F2510
unsigned long long Graphics::MaterialObjectInstance::GetCategories()
{
    if (this->semantic != 0)
        return this->semantic->GetCategories();
    return 0;
}
