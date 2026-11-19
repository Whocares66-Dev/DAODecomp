namespace ECBase {
class ECString {
public:
    bool operator==(unsigned short* text);
};
}

class String {
public:
    int WideToLong();
};

class ScriptBackend {
public:
    float ForScript_StringToFloat();
};

class Graphics {
public:
    static unsigned int __stdcall ParseSamplerStateValue(void* value);
};

// FUNCTION: 0x004F9F10
unsigned int __stdcall Graphics::ParseSamplerStateValue(void* value)
{
    ECBase::ECString* s = (ECBase::ECString*)value;
    if (s->operator==((unsigned short*)L"TEXADD_WRAP")) return 0;
    if (s->operator==((unsigned short*)L"TEXADD_MIRROR")) return 1;
    if (s->operator==((unsigned short*)L"TEXADD_CLAMP")) return 2;
    if (s->operator==((unsigned short*)L"TEXADD_BORDER")) return 3;
    if (s->operator==((unsigned short*)L"TEXADD_MIRRORONCE")) return 4;
    if (s->operator==((unsigned short*)L"TEXFILT_NONE")) return 5;
    if (s->operator==((unsigned short*)L"TEXFILT_POINT")) return 6;
    if (s->operator==((unsigned short*)L"TEXFILT_LINEAR")) return 7;
    if (s->operator==((unsigned short*)L"TEXFILT_ANISOTROPIC")) return 8;
    if (s->operator==((unsigned short*)L"TEXFILT_PYRAMIDALQUAD")) return 9;
    if (s->operator==((unsigned short*)L"TEXFILT_GAUSSIANQUAD")) return 10;
    int result = ((String*)value)->WideToLong();
    if (result == 0) {
        float f = ((ScriptBackend*)value)->ForScript_StringToFloat();
        if (f != 0.0f) return *(unsigned int*)&f;
    }
    return (unsigned int)result;
}
