// The original translation unit for Console::ConsoleString (0x008449A0..0x00844BE0).
#include "PCH/AppPCH.h"
#define NOMINMAX

#include "Console/ConsoleString.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"

static Console::ConsoleColorValue s_defaultVisibleColor = {{{255.0f, 255.0f, 255.0f, 255.0f}}};

static Console::ConsoleColorValue s_defaultFadedColor = {{{255.0f, 255.0f, 255.0f, 0.0f}}};

int Console::ConsoleString::s_nextId = 1;

// FUNCTION: 0x00AD3890 `dynamic initializer for 'Console::ConsoleString::s_visibleColor''
// FUNCTION: 0x00AD8AB0 `dynamic atexit destructor for 'Console::ConsoleString::s_visibleColor''
Console::ConsoleColor Console::ConsoleString::s_visibleColor(s_defaultVisibleColor);

// FUNCTION: 0x00AD38D0 `dynamic initializer for 'Console::ConsoleString::s_fadedColor''
// FUNCTION: 0x00AD8AC0 `dynamic atexit destructor for 'Console::ConsoleString::s_fadedColor''
Console::ConsoleColor Console::ConsoleString::s_fadedColor(s_defaultFadedColor);

// folded in the exe with Stub::SetFloat_0x20 (0x00A55D60); out of line here: the constructor
// 0x008449B0 calls it
void Console::ConsoleString::SetTimeToLive(float seconds)
{
    remainingSeconds = seconds;
}

// FUNCTION: 0x008449A0
void Console::ConsoleString::SetText(const wchar_t *text)
{
    str.Assign(text);
}

// From src/App/0x008449B0_Console_ConsoleString_ConsoleString.cpp
// FUNCTION: 0x008449B0
Console::ConsoleString::ConsoleString(const wchar_t *text, float timeToLive)
{
    color.components[0] = 0.0f;
    color.components[1] = 0.0f;
    color.components[2] = 0.0f;
    color.components[3] = 0.0f;
    SetText(text);
    SetTimeToLive(timeToLive);
    double fade = s_lineFadeSeconds;
    int *d = color.words;
    const int *sc = s_visibleColor.words;
    d[0] = sc[0];
    d[1] = sc[1];
    d[2] = sc[2];
    d[3] = sc[3];
    fadeSeconds = (float)fade;
    if (remainingSeconds < 5.0f)
    {
        fadeSeconds = remainingSeconds;
    }
    id = s_nextId;
    s_nextId = s_nextId + 1;
}

// From src/App/0x00844A80_Console_ConsoleString_GetColor.cpp
// FUNCTION: 0x00844A80
float *Console::ConsoleString::GetColor()
{
    return color.components;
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
    if (remainingSeconds >= 5.0f)
    {
        color.words[0] = s_visibleColor.words[0];
        color.words[1] = s_visibleColor.words[1];
        color.words[2] = s_visibleColor.words[2];
        color.words[3] = s_visibleColor.words[3];
        return;
    }
    float t = remainingSeconds / fadeSeconds;
    if (t < 0.0f)
    {
        color.words[0] = s_fadedColor.words[0];
        color.words[1] = s_fadedColor.words[1];
        color.words[2] = s_fadedColor.words[2];
        color.words[3] = s_fadedColor.words[3];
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
                                                                      (const Math::Vector4f *)&s_visibleColor))
                 ->Add(sum, &Math::Vector4f::Scaled_cdecl((Math::Vector4f *)scaledFaded, 1.0f - t,
                                                         (const Math::Vector4f *)&s_fadedColor)->x);
    color.words[0] = r[0];
    color.words[1] = r[1];
    color.words[2] = r[2];
    color.words[3] = r[3];
}

// FUNCTION: 0x00844BC0
bool Console::ConsoleString::Update(float dt)
{
    remainingSeconds = remainingSeconds - dt;
    if (str.empty())
    {
        return false;
    }
    UpdateColor();
    if (remainingSeconds < 0.0f)
    {
        return false;
    }
    return true;
}
