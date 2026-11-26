#include "Console/ConsoleString.h"

// FUNCTION: 0x008449B0
Console::ConsoleString::ConsoleString(const wchar_t* text, float timeToLive)
{
    *(float*)&unk28 = 0.0f;
    *(float*)&unk2C = 0.0f;
    *(float*)&unk30 = 0.0f;
    *(float*)&unk34 = 0.0f;
    SetText(text);
    vf14(timeToLive);
    double fade = s_lineFadeSeconds;
    int* d = &unk28;
    const int* sc = s_visibleColor;
    d[0] = sc[0];
    d[1] = sc[1];
    d[2] = sc[2];
    d[3] = sc[3];
    unk24 = (float)fade;
    if (unk20 < 5.0f) {
        unk24 = unk20;
    }
    unk38 = s_nextId;
    s_nextId = s_nextId + 1;
}
