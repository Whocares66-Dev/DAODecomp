// std::_Copy_opt over Graphics::MaterialTextureDeclaration (0x40 bytes): an int, a wstring at +4,
// a wstring at +0x20, an int at +0x3c. Copies each element with the implicit operator=.

namespace std {
class wstring {
public:
    int pad[7];   // 0x1c bytes, as the game's wstring
    wstring& operator=(const wstring& o);
};

template<class _II, class _OI>
_OI _Copy_opt(_II _First, _II _Last, _OI _Dest)
{
    for (; _First != _Last; ++_First, ++_Dest)
        *_Dest = *_First;
    return _Dest;
}
}

namespace Graphics {
struct MaterialTextureDeclaration {
    int unk0;
    std::wstring unk4;
    std::wstring unk20;
    int unk3C;
};
}

template Graphics::MaterialTextureDeclaration* std::_Copy_opt<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*>(Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*);

// FUNCTION: 0x004FEA70 std::_Copy_opt<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*>
