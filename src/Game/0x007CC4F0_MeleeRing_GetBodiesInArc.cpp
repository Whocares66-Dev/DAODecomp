extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <math.h>

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

namespace std { template<class T> class vector { public: void push_back(const T&); }; }
namespace Core { template<class T> int VectorIndexOf(std::vector<T>*, T*); }
typedef int (__thiscall *IndexOfUInt)(std::vector<unsigned int>*, unsigned int*);

class MeleeRing {
public:
    class Place {
    public:
        char pad0[0xC];
        unsigned int bodyId;
    };
    char pad0[0x14];
    float degreesPerPlace;
    int countIndex;
    float disabledStart;
    float disabledEnd;
    char pad1[0x24];
    Place** placesData;
    unsigned int placesCount;
    void WrapAngle(void* degrees);
    static float __stdcall ArcLength(float start, float end);
    unsigned int FloorToPlace(float degrees);
    unsigned int CeilToPlace(float degrees);
    unsigned int WrapPlaceIndex(int index);
    void GetBodiesInArc(std::vector<unsigned int>* out, float start, float end);
};

__declspec(noinline) float __stdcall MeleeRing::ArcLength(float start, float end)
{
    float d = end - start;
    if (end < start)
        d = (360.0 - start) + end;
    return d;
}

// FUNCTION: 0x007CC4F0
void MeleeRing::GetBodiesInArc(std::vector<unsigned int>* out, float start, float end)
{
    WrapAngle(&start);
    WrapAngle(&end);
    unsigned int index = FloorToPlace(start);
    typedef float (__thiscall *ArcLengthCall)(MeleeRing*, float, float);
    unsigned int count = CeilToPlace(((ArcLengthCall)&MeleeRing::ArcLength)(this, start, end));
    unsigned int first = index;
    for (; index < first + count; ++index) {
        unsigned int w = WrapPlaceIndex(index);
        Place** pp;
        if (w >= placesCount)
            pp = &ECBase::ECStaticArray<MeleeRing::Place*>::s_default;
        else
            pp = placesData + w;
        Place* place = *pp;
        if (place->bodyId !=  0xFFFFFFFFu) {
            *(unsigned int*)&start = place->bodyId;
            _ReadWriteBarrier();
            if (((IndexOfUInt)&Core::VectorIndexOf<unsigned int>)(out, (unsigned int*)&start) == -1)
                out->push_back(*(unsigned int*)&start);
        }
    }
}
