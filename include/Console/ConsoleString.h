#pragma once
// sizeof 0x3C (proven-class-sizes).
#include <stddef.h>
#include "ECBase/ECString.h"

namespace Console
{
extern float s_lineFadeSeconds;

class ConsoleString
{
  public:
    virtual ~ConsoleString();                  // slot 0, 0x00844BA0 (scalar deleting)
    virtual bool Update(float dt);             // slot 1, 0x00844BC0
    virtual void *vf08();                      // slot 2
    virtual int *GetColor();                   // slot 3, 0x00844A80
    virtual int vf10();                        // slot 4, returns unk38 (folded Stub::GetDword_0x38 0x00870300)
    virtual void vf14(float seconds);          // slot 5, 0x00A55D60
    virtual void SetText(const wchar_t *text); // slot 6, 0x008449A0

    ConsoleString();                                      // 0x00844A90
    ConsoleString(const wchar_t *text, float timeToLive); // 0x008449B0
    void UpdateColor();                                   // 0x00844AA0

    static int s_visibleColor[4];
    static int s_fadedColor[4];
    static int s_nextId;

    ECBase::ECString str; // +0x4
    float unk20;          // +0x20
    float unk24;          // +0x24
    int unk28;            // +0x28
    int unk2C;            // +0x2C
    int unk30;            // +0x30
    int unk34;            // +0x34
    int unk38;            // +0x38
};
} // namespace Console
typedef char ConsoleString_size[sizeof(Console::ConsoleString) == 0x3C ? 1 : -1];
typedef char ConsoleString_str[offsetof(Console::ConsoleString, str) == 0x4 ? 1 : -1];
typedef char ConsoleString_unk20[offsetof(Console::ConsoleString, unk20) == 0x20 ? 1 : -1];
