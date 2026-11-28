#include "Console/ConsoleString.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <string>

template <> std::basic_string<wchar_t>::~basic_string();

// From src/App/0x008449A0_Console_ConsoleString_SetText.cpp

// FUNCTION: 0x008449A0
void Console::ConsoleString::SetText(const wchar_t *text)
{
    str.Assign(text);
}

// From src/App/0x008449B0_Console_ConsoleString_ConsoleString.cpp
// FUNCTION: 0x008449B0
Console::ConsoleString::ConsoleString(const wchar_t *text, float timeToLive)
{
    *(float *)&unk28 = 0.0f;
    *(float *)&unk2C = 0.0f;
    *(float *)&unk30 = 0.0f;
    *(float *)&unk34 = 0.0f;
    SetText(text);
    vf14(timeToLive);
    double fade = s_lineFadeSeconds;
    int *d = &unk28;
    const int *sc = s_visibleColor;
    d[0] = sc[0];
    d[1] = sc[1];
    d[2] = sc[2];
    d[3] = sc[3];
    unk24 = (float)fade;
    if (unk20 < 5.0f)
    {
        unk24 = unk20;
    }
    unk38 = s_nextId;
    s_nextId = s_nextId + 1;
}

// From src/App/0x00844A80_Console_ConsoleString_GetColor.cpp
// FUNCTION: 0x00844A80
int *Console::ConsoleString::GetColor()
{
    return &unk28;
}

// From src/App/0x00844A90_Console_ConsoleString_ConsoleString.cpp
// FUNCTION: 0x00844A90
Console::ConsoleString::~ConsoleString()
{
}

// From src/App/0x00844AA0_Console_ConsoleString_UpdateColor.cpp
// FUNCTION: 0x00844AA0
void Console::ConsoleString::UpdateColor()
{
    if (unk20 >= 5.0f)
    {
        unk28 = s_visibleColor[0];
        unk2C = s_visibleColor[1];
        unk30 = s_visibleColor[2];
        unk34 = s_visibleColor[3];
        return;
    }
    float t = unk20 / unk24;
    if (t < 0.0f)
    {
        unk28 = s_fadedColor[0];
        unk2C = s_fadedColor[1];
        unk30 = s_fadedColor[2];
        unk34 = s_fadedColor[3];
        return;
    }
    if (t >= 1.0f)
    {
        t = 1.0f;
    }
    int scaledFaded[4];
    int sum[4];
    int scaledVisible[4];
    int *r = (int *)((Math::VectorUA4f *)Math::Vector4f::Scaled_cdecl((Math::Vector4f *)scaledVisible, t,
                                                                      (const Math::Vector4f *)s_visibleColor))
                 ->Add(sum, Math::Vector4f::Scaled_cdecl((Math::Vector4f *)scaledFaded, 1.0f - t,
                                                         (const Math::Vector4f *)s_fadedColor));
    unk28 = r[0];
    unk2C = r[1];
    unk30 = r[2];
    unk34 = r[3];
}
