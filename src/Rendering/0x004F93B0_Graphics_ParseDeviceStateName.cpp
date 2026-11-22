namespace ECBase { class ECString { public: bool operator==(const wchar_t*); }; }
namespace Graphics { int __stdcall ParseDeviceStateName(ECBase::ECString* name); }
// FUNCTION: 0x004F93B0
int __stdcall Graphics::ParseDeviceStateName(ECBase::ECString* name)
{
    if (*name == L"DS_ZENABLE") return 0;
    if (*name == L"DS_FILLMODE") return 1;
    if (*name == L"DS_SHADEMODE") return 2;
    if (*name == L"DS_ZWRITEENABLE") return 3;
    if (*name == L"DS_ALPHATESTENABLE") return 4;
    if (*name == L"DS_SRCBLEND") return 5;
    if (*name == L"DS_DESTBLEND") return 6;
    if (*name == L"DS_CULLMODE") return 7;
    if (*name == L"DS_ZFUNC") return 8;
    if (*name == L"DS_ALPHAREF") return 9;
    if (*name == L"DS_ALPHAFUNC") return 10;
    if (*name == L"DS_ALPHABLENDENABLE") return 11;
    if (*name == L"DS_FOGENABLE") return 12;
    if (*name == L"DS_FOGCOLOR") return 13;
    if (*name == L"DS_FOGTABLEMODE") return 14;
    if (*name == L"DS_FOGSTART") return 15;
    if (*name == L"DS_FOGEND") return 16;
    if (*name == L"DS_FOGDENSITY") return 17;
    if (*name == L"DS_RANGEFOGENABLE") return 18;
    if (*name == L"DS_STENCILENABLE") return 19;
    if (*name == L"DS_STENCILFAIL") return 20;
    if (*name == L"DS_STENCILZFAIL") return 21;
    if (*name == L"DS_STENCILPASS") return 22;
    if (*name == L"DS_STENCILFUNC") return 23;
    if (*name == L"DS_STENCILREF") return 24;
    if (*name == L"DS_STENCILMASK") return 25;
    if (*name == L"DS_STENCILWRITEMASK") return 26;
    if (*name == L"DS_CLIPPING") return 27;
    if (*name == L"DS_FOGVERTEXMODE") return 28;
    if (*name == L"DS_CLIPPLANEENABLE") return 29;
    if (*name == L"DS_MULTISAMPLEANTIALIAS") return 30;
    if (*name == L"DS_MULTISAMPLEMASK") return 31;
    if (*name == L"DS_COLORWRITEMASK") return 32;
    if (*name == L"DS_BLENDOP") return 33;
    if (*name == L"DS_SCISSORTESTENABLE") return 34;
    if (*name == L"DS_SLOPESCALEDEPTHBIAS") return 35;
    if (*name == L"DS_TWOSIDEDSTENCILMODE") return 36;
    if (*name == L"DS_CCW_STENCILFAIL") return 37;
    if (*name == L"DS_CCW_STENCILZFAIL") return 38;
    if (*name == L"DS_CCW_STENCILPASS") return 39;
    if (*name == L"DS_CCW_STENCILFUNC") return 40;
    if (*name == L"DS_COLORWRITEMASK1") return 41;
    if (*name == L"DS_COLORWRITEMASK2") return 42;
    if (*name == L"DS_COLORWRITEMASK3") return 43;
    if (*name == L"DS_BLENDFACTOR") return 44;
    if (*name == L"DS_SRGBWRITEENABLE") return 45;
    if (*name == L"DS_DEPTHBIAS") return 46;
    if (*name == L"DS_SEPARATEALPHABLENDENABLE") return 47;
    if (*name == L"DS_SRCBLENDALPHA") return 48;
    if (*name == L"DS_DESTBLENDALPHA") return 49;
    return (*name == L"DS_BLENDOPALPHA") ? 50 : -1;
}
