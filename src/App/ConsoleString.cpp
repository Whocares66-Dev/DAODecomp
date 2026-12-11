// The original translation unit for Console::ConsoleString (0x008449A0..0x00844BE0).
#include "PCH/AppPCH.h"
#define NOMINMAX

#include "Console/ConsoleString.h"

static float s_defaultVisibleColor[4] = {255.0f, 255.0f, 255.0f, 255.0f};

static float s_defaultFadedColor[4] = {255.0f, 255.0f, 255.0f, 0.0f};

int Console::ConsoleString::s_nextId = 1;

// FUNCTION: 0x00AD3890 `dynamic initializer for 'Console::ConsoleString::s_visibleColor''
// FUNCTION: 0x00AD8AB0 `dynamic atexit destructor for 'Console::ConsoleString::s_visibleColor''
Math::PointUA4f Console::ConsoleString::s_visibleColor(s_defaultVisibleColor);

// FUNCTION: 0x00AD38D0 `dynamic initializer for 'Console::ConsoleString::s_fadedColor''
// FUNCTION: 0x00AD8AC0 `dynamic atexit destructor for 'Console::ConsoleString::s_fadedColor''
Math::PointUA4f Console::ConsoleString::s_fadedColor(s_defaultFadedColor);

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

// FUNCTION: 0x008449B0
Console::ConsoleString::ConsoleString(const wchar_t *text, float timeToLive) : color(0.0f, 0.0f, 0.0f, 0.0f)
{
    SetText(text);
    SetTimeToLive(timeToLive);
    double fade = s_lineFadeSeconds;
    color = s_visibleColor;
    fadeSeconds = (float)fade;
    if (remainingSeconds < 5.0f)
    {
        fadeSeconds = remainingSeconds;
    }
    id = s_nextId;
    s_nextId = s_nextId + 1;
}

// FUNCTION: 0x00844A80
float *Console::ConsoleString::GetColor()
{
    return &color.x;
}

// FUNCTION: 0x00844A90
Console::ConsoleString::~ConsoleString()
{
}

// FUNCTION: 0x00844AA0
void Console::ConsoleString::UpdateColor()
{
    if (remainingSeconds >= 5.0f)
    {
        color = s_visibleColor;
        return;
    }
    float t = remainingSeconds / fadeSeconds;
    if (t < 0.0f)
    {
        color = s_fadedColor;
        return;
    }
    if (t >= 1.0f)
    {
        t = 1.0f;
    }
    color = Math::PointUA4f::Scaled_cdecl(t, s_visibleColor).Add(Math::PointUA4f::Scaled_cdecl(1.0f - t, s_fadedColor));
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
