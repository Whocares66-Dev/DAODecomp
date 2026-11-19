// Candidate for 0x007CB240 MeleeRing::MarkDisabledArc.
#include <math.h>

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

class MeleeRing {
public:
    class Place {
    public:
        char pad0[8];
        bool disabled;
    };
    char pad0[0x14];
    float degreesPerPlace;
    int countIndex;
    float disabledStart;
    float disabledEnd;
    char pad1[0x24];
    Place** placesData;
    unsigned int placesCount;
    void ClearDisabled();
    void WrapAngle(void* degrees);
    static float __stdcall ArcLength(float start, float end);
    unsigned int FloorToPlace(float degrees);
    unsigned int CeilToPlace(float degrees);
    unsigned int WrapPlaceIndex(int index);
    void MarkDisabledArc(float facing);
};

__declspec(noinline) void MeleeRing::ClearDisabled()
{
    placesCount = 0;
}

__declspec(noinline) float __stdcall MeleeRing::ArcLength(float start, float end)
{
    float d = end - start;
    if (end < start)
        d = (360.0 - start) + end;
    return d;
}

__declspec(noinline) unsigned int MeleeRing::CeilToPlace(float degrees)
{
    float q = degrees / degreesPerPlace;
    float c = (float)ceil(q);
    return (unsigned int)c;
}

// FUNCTION: 0x007CB240
void MeleeRing::MarkDisabledArc(float facing)
{
    unsigned int index;
    unsigned int end;
    ClearDisabled();
    float start = disabledStart;
    float len = ArcLength(start, disabledEnd);
    unsigned int n = CeilToPlace(len);
    if (n > 0) {
        start = start + facing;
        WrapAngle(&start);
        index = FloorToPlace(start);
        end = index + n;
        for (; index < end; ++index) {
            unsigned int w = WrapPlaceIndex(index);
            Place** pp;
            if (w >= placesCount)
                pp = &ECBase::ECStaticArray<MeleeRing::Place*>::s_default;
            else
                pp = placesData + w;
            (*pp)->disabled = true;
        }
    }
}
