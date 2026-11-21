#include "../../include/Graphics/MaterialParamSetRef.h"

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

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
void MaterialParamSetRef::ReadAttributes(wchar_t** attributes)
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
