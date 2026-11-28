#include "Animation/AnimationManager.h"
#include "Animation/RandomWaveController.h"

namespace Stub
{
class Unused
{
  public:
    void *GetDword_0x0();
};
} // namespace Stub

void __cdecl _invalid_parameter_noinfo();

namespace stdext
{
template <class K, class V> class hash_map
{
  public:
    void *find(void *out, const void *key);
};
} // namespace stdext

namespace Animation
{
class ModelAnimationTree
{
  public:
    int pad0[9];
    stdext::hash_map<const wchar_t *, int> nameMap;
    int FindEntryIndex(const void *nameKey);
};
} // namespace Animation

using namespace Animation;

#pragma pack(push, 1)
struct FindResult
{
    int node;
    int entry;
    bool found;
};
#pragma pack(pop)

struct FindOut
{
    int a;
    int b;
    int c;
};

namespace Animation
{
extern unsigned int g_randomWaveSeed;

}

// From src/Animation/0x00810A60_Animation_AnimationManager_NameMap_operator.cpp
// FUNCTION: 0x00810A60 std::map<ECBase::ECString,Multithreading::SynchSafePointer<?>>::operator[]
template class std::map<ECBase::ECString, Multithreading::SynchSafePointer<Animation::AnimationTree> >;

// From src/Animation/0x00812320_Animation_ModelAnimationTree_FindEntryIndex.cpp
// FUNCTION: 0x00812320
int ModelAnimationTree::FindEntryIndex(const void *nameKey)
{
    FindOut out;
    FindResult r = *(FindResult *)nameMap.find(&out, &nameKey);
    if (r.found)
    {
        if (r.node == 0)
        {
            _invalid_parameter_noinfo();
        }
        if (r.entry == *(int *)(r.node + 4))
        {
            _invalid_parameter_noinfo();
        }
        return *(int *)(r.entry + 0xc);
    }
    return -1;
}

// From src/Animation/0x008156E0_Animation_RandomWaveController_Update.cpp
// FUNCTION: 0x008156E0
template <class T> void Animation::RandomWaveController<T>::Update(double delta)
{
    this->time = delta + this->time;
    if (this->time > this->length)
    {
        unsigned int a = Animation::g_randomWaveSeed * 0x343fd + 0x269ec3;
        this->time = 0.0;
        int r1 = (a >> 16) & 0x7fff;
        a = a * 0x343fd + 0x269ec3;
        Animation::g_randomWaveSeed = a;
        int r2 = (a >> 16) & 0x7fff;
        float f1 = (float)((double)r1 * 6.103701889514923e-05 - 1.0);
        this->length = f1 * this->periodDelta + this->period;
        this->fromValue = this->toValue;
        float g = (float)(6.103701889514923e-05 * (float)r2 - 1.0);
        this->toValue = this->variation * this->base * g + this->base;
        *this->target = this->fromValue;
        return;
    }
    float f = (float)(this->time / this->length);
    f = (f > 1.0f && f < 0.0f) ? f : 0.0f;
    float s = f * f * (3.0 - 2.0 * f);
    float v = (1.0 - s) * this->fromValue + this->toValue * s;
    *this->target = v;
}

template class Animation::RandomWaveController<float>;
