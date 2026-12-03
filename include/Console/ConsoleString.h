#pragma once
// sizeof 0x3C (proven-class-sizes).
#include <stddef.h>
#include "ECBase/ECString.h"

namespace Console
{
extern const float s_lineFadeSeconds;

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

    static int s_visibleColor[4];
    static int s_fadedColor[4];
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
