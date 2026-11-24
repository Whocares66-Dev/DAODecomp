#include "Graphics/MaterialLogicTestTemp.h"

// the address library's String: the engine's text-to-number helpers (0x004C0990 WideToLong), called on an ECString
class String {
public:
    int WideToLong();
};

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// The base constructor's body is visible in this unit (the builder's own file, 0x005095F0) but not inline.
__declspec(noinline) Graphics::MaterialBuilderTemp::MaterialBuilderTemp(unsigned int kind)
{
    this->kind = kind;
}

// FUNCTION: 0x005095A0
void Graphics::MaterialLogicTestTemp::SetShaderModel(const ECBase::ECString& value)
{
    int r = ((String*)&value)->WideToLong();
    if (r == 3) {
        testFlags = testFlags | 1;
        return;
    }
    if (r == 2) {
        testFlags = testFlags | 2;
        unsigned int v = testFlags;
        if (v & 0x1c) {
            testFlags = v & 0xffffffe3;
        }
    }
}

// FUNCTION: 0x0050A2A0
Graphics::MaterialLogicTestTemp::MaterialLogicTestTemp()
    : Graphics::MaterialBuilderTemp(0x200)
{
    testFlags = 0;
}

// FUNCTION: 0x0050ADA0
void Graphics::MaterialLogicTestTemp::SetDetail(const ECBase::ECString& value)
{
    const wchar_t* string1 = value.c_str();
    if ((testFlags & 2) == 0) {
        if (_wcsicmp(string1, L"HIGH") == 0) {
            testFlags = testFlags | 4;
            return;
        }
        if (_wcsicmp(string1, L"MEDIUM") == 0) {
            testFlags = testFlags | 8;
            return;
        }
        if (_wcsicmp(string1, L"LOW") == 0) {
            testFlags = testFlags | 0x10;
        }
    }
}

// FUNCTION: 0x0050B1E0
void Graphics::MaterialLogicTestTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"ShaderModel") == 0) {
            SetShaderModel(ECBase::ECString(attributes[i + 1]));
        }
        if (_wcsicmp(attributes[i], L"Detail") == 0) {
            SetDetail(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}
