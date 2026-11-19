namespace ECBase {
class ECString {
public:
    bool operator==(unsigned short* text);
};
}

class Graphics {
public:
    static int __stdcall ParseSamplerStateName(void* name);
};

// FUNCTION: 0x004F9DE0
int __stdcall Graphics::ParseSamplerStateName(void* name)
{
    bool bVar1;

    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_ADDRESSU");
    if (bVar1) {
        return 0;
    }
    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_ADDRESSV");
    if (bVar1) {
        return 1;
    }
    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_ADDRESSW");
    if (bVar1) {
        return 2;
    }
    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_MAGFILTER");
    if (bVar1) {
        return 3;
    }
    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_MINFILTER");
    if (bVar1) {
        return 4;
    }
    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_MIPFILTER");
    if (bVar1) {
        return 5;
    }
    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_MIPMAPLODBIAS");
    if (bVar1) {
        return 6;
    }
    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_MAXMIPLEVEL");
    if (bVar1) {
        return 7;
    }
    bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_MAXANISOTROPY");
    if (!bVar1) {
        bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_SRGBTEXTURE");
        if (bVar1) {
            return 9;
        }
        bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_ELEMENTINDEX");
        if (bVar1) {
            return 10;
        }
        bVar1 = ((ECBase::ECString*)name)->operator==((unsigned short*)L"SAMP_BORDERCOLOR");
        if (bVar1) {
            return 0xb;
        }
    }
    return -1;
}
