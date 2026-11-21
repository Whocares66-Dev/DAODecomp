#include <algorithm>
#include <functional>
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    bool empty();
    void push_back(const T& value);
};
}
namespace EC { namespace Cutscene {
template<class T> T* __fastcall VectorBackOrDefault(std::vector<T>* times);
class Actor {
public:
    void CollectStepTimes(float prev, float time, std::vector<float>& outTimes);
};
}}
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    T& operator[](unsigned i) {
        T* const& p = first;
        if (!first || i >= size())
            return s_default;
        return p[i];
    }
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
};
}
void __cdecl _invalid_parameter_noinfo();
class CutscenePlayer {
public:
    int pad0[3];
    float clock;
    int pad1[(0x1c8 - 0x10) / 4];
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;
    void CollectStepTimes(float prevTime, std::vector<float>& outTimes);
};
// FUNCTION: 0x007DA0F0
void CutscenePlayer::CollectStepTimes(float prevTime, std::vector<float>& outTimes) {
    for (unsigned i = 0; i < actors.size(); ++i)
        actors[i]->CollectStepTimes(clock - prevTime, clock, outTimes);
    float* last = outTimes.last;
    if (outTimes.first > last)
        _invalid_parameter_noinfo();
    float* first = outTimes.first;
    if (first > outTimes.last)
        _invalid_parameter_noinfo();
    std::less<float> cmp;
    std::sort(first, last, cmp);

    bool append = outTimes.empty();
    if (append) {
        // VC8 folds this repeated guard and keeps outTimes in ebp.
        if (append)
            outTimes.push_back(clock);
        return;
    }
    append = *EC::Cutscene::VectorBackOrDefault<float>(&outTimes) + 0.0001 < clock;
    if (append)
        outTimes.push_back(clock);
}
