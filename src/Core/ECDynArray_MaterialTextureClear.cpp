#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include <vector>

// From src/Core/0x00500C20_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x00500C20
template <>
inline __declspec(noinline) void ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::Clear(bool release)
{
    if (release)
    {
        erase(begin(), end());
        std::vector<Graphics::MaterialTextureDeclaration>().swap(*this);
    }
    else
    {
        if (!empty())
            resize(0);
    }
}

extern __declspec(selectany) void (
    ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::*const g_emit_MaterialTextureDeclaration_Clear)(bool) =
    &ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::Clear;
