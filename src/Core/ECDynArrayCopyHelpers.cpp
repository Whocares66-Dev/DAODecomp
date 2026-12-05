#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include <vector>

// Defined in ECDynArrayInstantiations.cpp (0x004AC430); kept out of line here so 0x005E6B00 is unambiguous.
template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(const ECDynArray &);

// From src/Core/0x00500C20_ECBase_ECDynArray_Clear.cpp
// Kept out of ECDynArray.cpp because ECDynArray.cpp forward-declares
// std::vector<Graphics::MaterialTextureDeclaration>::~vector() out of line.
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

// FUNCTION: 0x005E6B00 ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray
template ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray(const ECDynArray &);

extern __declspec(selectany) void (
    ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::*const g_emit_MaterialTextureDeclaration_Clear)(bool) =
    &ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::Clear;
