#include "../../include/Graphics/MaterialEffectStageTemp.h"



int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// From src/Rendering/0x005092F0_Graphics_MaterialEffectStageTemp_ReadAttributes.cpp
// FUNCTION: 0x005092F0
void Graphics::MaterialEffectStageTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"id") == 0)
            name.Assign(attributes[i + 1]);
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x0050A2E0_Graphics_MaterialEffectStageTemp_MaterialEffectStageTemp.cpp
// FUNCTION: 0x0050A2E0
Graphics::MaterialEffectStageTemp::MaterialEffectStageTemp()
    : MaterialBuilderTemp(0x400)
{
}

// From src/Rendering/0x0050A340_Graphics_MaterialEffectStageTemp_MaterialEffectStageTemp.cpp
// FUNCTION: 0x0050A340
Graphics::MaterialEffectStageTemp::~MaterialEffectStageTemp()
{
}


