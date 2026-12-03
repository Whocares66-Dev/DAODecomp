#pragma once
// sizeof 0x3C (proven-class-sizes).
#include <stddef.h>
#include "ECBase/ECString.h"

namespace Console
{
extern const float s_lineFadeSeconds;

// An RGBA line color, 0 to 255 per component, kept as the raw words the line copies (the exe builds two constant
// ones as static data and copy-initializes the two line colors from them).
struct ConsoleColorValue
{
    ConsoleColorValue(float r, float g, float b, float a)
    {
        components[0] = r;
        components[1] = g;
        components[2] = b;
        components[3] = a;
    }
    union {
        float components[4];
        int words[4];
    };
};

class ConsoleColor : public ConsoleColorValue
{
  public:
    ConsoleColor(const ConsoleColorValue &other) : ConsoleColorValue(0.0f, 0.0f, 0.0f, 0.0f)
    {
        words[0] = other.words[0];
        words[1] = other.words[1];
        words[2] = other.words[2];
        words[3] = other.words[3];
    }
    ~ConsoleColor()
    {
    }
};

class ConsoleString
{
  public:
    virtual ~ConsoleString();                  // slot 0, 0x00844A90 (scalar deleting destructor at 0x00844BA0)
    virtual bool Update(float dt);             // slot 1, 0x00844BC0
    virtual ECBase::ECString *GetText();       // slot 2, folded Stub::GetAddress_0x4 at 0x006EF100
    virtual int *GetColor();                   // slot 3, 0x00844A80
    virtual int GetId();                       // slot 4, folded Stub::GetDword_0x38 at 0x00870300
    virtual void SetTimeToLive(float seconds); // slot 5, 0x00A55D60
    virtual void SetText(const wchar_t *text); // slot 6, 0x008449A0

    ConsoleString();
    ConsoleString(const wchar_t *text, float timeToLive); // 0x008449B0
    void UpdateColor();                                   // 0x00844AA0

    static ConsoleColor s_visibleColor;
    static ConsoleColor s_fadedColor;
    static int s_nextId;

    ECBase::ECString str;   // +0x4
    float remainingSeconds; // +0x20
    float fadeSeconds;      // +0x24
    int color[4];           // +0x28, floating-point color components stored as raw words
    int id;                 // +0x38
};
} // namespace Console
typedef char ConsoleString_size[sizeof(Console::ConsoleString) == 0x3C ? 1 : -1];
typedef char ConsoleString_str[offsetof(Console::ConsoleString, str) == 0x4 ? 1 : -1];
typedef char ConsoleString_remainingSeconds[offsetof(Console::ConsoleString, remainingSeconds) == 0x20 ? 1 : -1];
