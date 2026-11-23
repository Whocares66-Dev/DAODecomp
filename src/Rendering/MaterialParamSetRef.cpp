// Keep the STL typedef distinct from the legacy class declared by the consolidated header.
#define wstring WideBasicString
#include "ECBase/ECString.h"
#undef wstring
#include "../../include/Graphics/MaterialParamSetRef.h"

// From src/Rendering/0x0050A190_Graphics_MaterialParamSetRef_MaterialParamSetRef.cpp
namespace Graphics {
// FUNCTION: 0x0050A190
MaterialParamSetRef::MaterialParamSetRef() : MaterialBuilderTemp(0x2000)
{
}
}

// From src/Rendering/0x0050A1F0_Graphics_MaterialParamSetRef_MaterialParamSetRef.cpp
namespace Graphics {
// FUNCTION: 0x0050A1F0
MaterialParamSetRef::~MaterialParamSetRef()
{
}
}

// From src/Rendering/0x0050A250_Graphics_MaterialParamSetRef_ReadAttributes.cpp
namespace Graphics {
// FUNCTION: 0x0050A250
void MaterialParamSetRef::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] != 0) {
        do {
            if (_wcsicmp(attributes[i], L"Ref") == 0) {
                ((ECBase::ECString*)&name)->Assign(attributes[i + 1]);
            }
            i += 2;
        } while (attributes[i] != 0);
    }
}
}
