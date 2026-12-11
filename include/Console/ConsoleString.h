#pragma once
// sizeof 0x3C (proven-class-sizes).
#include "Math/PointUA4f.h"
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
    virtual float *GetColor();                  // slot 3, 0x00844A80
    virtual int GetId();                       // slot 4, folded Stub::GetDword_0x38 at 0x00870300
    virtual void SetTimeToLive(float seconds); // slot 5, 0x00A55D60
    virtual void SetText(const wchar_t *text); // slot 6, 0x008449A0

    ConsoleString();
    ConsoleString(const wchar_t *text, float timeToLive); // 0x008449B0
    void UpdateColor();                                   // 0x00844AA0

    static Math::PointUA4f s_visibleColor;
    static Math::PointUA4f s_fadedColor;
    static int s_nextId;

    ECBase::ECString str;   // +0x4
    float remainingSeconds; // +0x20
    float fadeSeconds;      // +0x24
    Math::PointUA4f color;  // +0x28
    int id;                 // +0x38
};
} // namespace Console
