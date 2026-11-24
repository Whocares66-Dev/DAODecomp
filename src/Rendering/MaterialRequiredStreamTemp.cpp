#include "Graphics/MaterialRequiredStreamTemp.h"

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// FUNCTION: 0x00509230
void Graphics::MaterialRequiredStreamTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    while (attributes[i] != 0) {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    }
}

// FUNCTION: 0x0050A3C0
Graphics::MaterialRequiredStreamTemp::MaterialRequiredStreamTemp() : MaterialBuilderTemp(0x80)
{
}

// FUNCTION: 0x0050A420
Graphics::MaterialRequiredStreamTemp::~MaterialRequiredStreamTemp()
{
}
