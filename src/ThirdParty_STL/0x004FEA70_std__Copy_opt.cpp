// std::_Copy_opt over Graphics::MaterialTextureDeclaration (0x40 bytes): an int, a wstring at +4,
// a wstring at +0x20, an int at +0x3c. Copies each element with the implicit operator=.
#include "Graphics/MaterialTextureDeclaration.h"

// Use the VC8 string implementation for assignment through the header's 28-byte layout.
#define wstring native_wstring
#include <string>
#undef wstring
template<> std::native_wstring& std::native_wstring::operator=(const std::native_wstring&);

namespace std {
template<class _II, class _OI>
_OI _Copy_opt(_II _First, _II _Last, _OI _Dest)
{
    for (; _First != _Last; ++_First, ++_Dest) {
        _Dest->parameterNameId = _First->parameterNameId;
        reinterpret_cast<native_wstring&>(_Dest->prefix) = reinterpret_cast<const native_wstring&>(_First->prefix);
        reinterpret_cast<native_wstring&>(_Dest->suffix) = reinterpret_cast<const native_wstring&>(_First->suffix);
        _Dest->defaultNameId = _First->defaultNameId;
    }
    return _Dest;
}
}

template Graphics::MaterialTextureDeclaration* std::_Copy_opt<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*>(Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*);

// FUNCTION: 0x004FEA70 std::_Copy_opt<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*>
