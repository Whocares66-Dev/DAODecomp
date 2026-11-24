#include "ECBase/ECString.h"
#include "../../include/Graphics/MaterialLogicTestTemp.h"

__declspec(noinline) Graphics::MaterialBuilderTemp::MaterialBuilderTemp(unsigned int kind)
{
    this->kind = kind;
}

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// From src/Rendering/0x005095A0_Graphics_MaterialLogicTestTemp_SetShaderModel.cpp
// FUNCTION: 0x005095A0
void Graphics::MaterialLogicTestTemp::SetShaderModel(const void* value)
{
    int r = ((String*)value)->WideToLong();
    if (r == 3) {
        unk8 = unk8 | 1;
        return;
    }
    if (r == 2) {
        unk8 = unk8 | 2;
        unsigned int v = unk8;
        if (v & 0x1c) {
            unk8 = v & 0xffffffe3;
        }
    }
}

// From src/Rendering/0x0050A2A0_Graphics_MaterialLogicTestTemp_MaterialLogicTestTemp.cpp
// FUNCTION: 0x0050A2A0
Graphics::MaterialLogicTestTemp::MaterialLogicTestTemp()
    : Graphics::MaterialBuilderTemp(0x200)
{
    unk8 = 0;
}

// From src/Rendering/0x0050ADA0_Graphics_MaterialLogicTestTemp_SetDetail.cpp
// FUNCTION: 0x0050ADA0
void Graphics::MaterialLogicTestTemp::SetDetail(String* value)
{
    wchar_t* string1;
    if (value->res >= 8) {
        string1 = value->ptr4;
    } else {
        string1 = (wchar_t*)((char*)value + 4);
    }
    if ((unk8 & 2) == 0) {
        if (_wcsicmp(string1, L"HIGH") == 0) {
            unk8 = unk8 | 4;
            return;
        }
        if (_wcsicmp(string1, L"MEDIUM") == 0) {
            unk8 = unk8 | 8;
            return;
        }
        if (_wcsicmp(string1, L"LOW") == 0) {
            unk8 = unk8 | 0x10;
        }
    }
}

// From src/Rendering/0x0050B1E0_Graphics_MaterialLogicTestTemp_ReadAttributes.cpp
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
