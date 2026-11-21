// Candidate for 0x00844AA0 Console::ConsoleString::UpdateColor.

#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

class Vector4f {
public:
    static void* __cdecl Scaled_cdecl(void* out, float scalar, void* vec);
};
}

namespace Console {
class ConsoleString {
public:
    virtual ~ConsoleString();
    virtual bool Update(float dt);
    virtual void vf08();
    virtual void* GetColor();
    virtual void vf10();
    virtual void vf14();
    virtual void SetText(void* text);
    static int s_visibleColor[4];
    static int s_fadedColor[4];
    int pad0[5];
    int unk18;
    int unk1C;
    float unk20;
    float unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    void UpdateColor();
};
}

struct V4Local {
    int x, y, z, w;
};

// FUNCTION: 0x00844AA0
void Console::ConsoleString::UpdateColor()
{
    if (unk20 >= 5.0f) {
        unk28 = s_visibleColor[0];
        unk2C = s_visibleColor[1];
        unk30 = s_visibleColor[2];
        unk34 = s_visibleColor[3];
        return;
    }
    float t = unk20 / unk24;
    if (t < 0.0f) {
        unk28 = s_fadedColor[0];
        unk2C = s_fadedColor[1];
        unk30 = s_fadedColor[2];
        unk34 = s_fadedColor[3];
        return;
    }
    if (t >= 1.0f) {
        t = 1.0f;
    }
    V4Local local30;
    V4Local local20;
    V4Local local10;
    int* r = (int*)((Math::VectorUA4f*)Math::Vector4f::Scaled_cdecl(&local10, t, s_visibleColor))->Add(&local20, Math::Vector4f::Scaled_cdecl(&local30, 1.0f - t, s_fadedColor));
    unk28 = r[0];
    unk2C = r[1];
    unk30 = r[2];
    unk34 = r[3];
}
