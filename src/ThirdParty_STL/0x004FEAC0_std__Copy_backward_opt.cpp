#pragma auto_inline(off)
#pragma inline_depth(0)
#include "Graphics/MaterialTextureDeclaration.h"  // verified class header (tools/adopt.py)

namespace std {
template<class _BI1, class _BI2>
_BI2 _Copy_backward_opt(_BI1 _First, _BI1 _Last, _BI2 _Dest)
{
    typedef std::wstring& (std::wstring::*Assign)(const std::wstring&);
    Assign assign = &std::wstring::operator=;
    while (_First != _Last) {
        --_Dest;
        --_Last;
        _Dest->parameterNameId = _Last->parameterNameId;
        (_Dest->prefix.*assign)(_Last->prefix);
        (_Dest->suffix.*assign)(_Last->suffix);
        _Dest->defaultNameId = _Last->defaultNameId;
    }
    return _Dest;
}
}

// FUNCTION: 0x004FEAC0 std::_Copy_backward_opt<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*>
template Graphics::MaterialTextureDeclaration* std::_Copy_backward_opt<Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*>(Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*);
