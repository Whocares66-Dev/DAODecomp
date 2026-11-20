namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
};

template<class _BI1, class _BI2>
_BI2 _Copy_backward_opt(_BI1 _First, _BI1 _Last, _BI2 _Dest)
{
    while (_First != _Last)
        *--_Dest = *--_Last;
    return _Dest;
}
}

namespace Graphics {
struct MaterialTextureDeclaration {
    unsigned int parameterNameId;
    std::wstring prefix;
    std::wstring suffix;
    unsigned int defaultNameId;
};
}

// FUNCTION: 0x004FEAC0 std::_Copy_backward_opt<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*>
template Graphics::MaterialTextureDeclaration* std::_Copy_backward_opt<Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*>(Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*);
