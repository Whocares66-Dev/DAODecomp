#include <windows.h>

namespace FMOD {
class Event {
public:
    static void __stdcall set3DAttributes(void* pos, void* vel, void* alt_pan, void* extra);
};
}

namespace EclipsePrivate {
class CContent {
public:
    void Set3DPosition(const float* pos);
};

class CContent_FMOD : public CContent {
public:
    int pad0[4];
    float directOcclusion;
    float reverbOcclusion;
    int pad1[0x24];
    FMOD::Event* unkA8;
    bool HasEvent(bool flag);
    void Set3DPosition(const float* pos);
};
}

// FUNCTION: 0x005C0880
void EclipsePrivate::CContent_FMOD::Set3DPosition(const float* pos)
{
    CContent::Set3DPosition(pos);
    if (HasEvent(true)) {
        float v[3];
        v[0] = pos[0];
        v[1] = pos[1];
        v[2] = pos[2];
        FMOD::Event::set3DAttributes(unkA8, v, 0, 0);
    }
}
