extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <vector>
namespace ECBase {
template<class T> class ECDynArray {
public:
    std::vector<T> storage;
    static T s_default;
    unsigned size() const { return storage.size(); }
    T& operator[](unsigned i) {
        if (i < storage.size())
            return storage[i];
        _ReadWriteBarrier();
        return s_default;
    }
};
}
class CutscenePlayer {
public:
    char pad0[0x94];
    int state;
};
namespace EC { namespace Cutscene {
template<class T> int __fastcall VectorContains(std::vector<T>*, void*, const T*);
// The linked specialization receives the vector in ECX and the value on the stack.
typedef bool (__thiscall *ContainsFloat)(std::vector<float>*, const float*);
class Actor {
public:
    class Action {
    public:
        virtual ~Action();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual void vf4();
        virtual void vf5();
        virtual void vf6();
        virtual bool vf7();
        float start;
        float stop;
    };
    void CollectStepTimes(float prev, float time, std::vector<float>& outTimes);

    char pad0[0x150];
    CutscenePlayer* player;
    char pad154[0x450 - 0x154];
    bool usesPose;
    char pad451[0x4D0 - 0x451];
    float transitionLength;
    float poseSpeed;
    float transitionDelay;
    char pad4DC[0x518 - 0x4DC];
    ECBase::ECDynArray<Action*> actions;
};
}}
extern double g_secondsPerAnimationFrame;
// FUNCTION: 0x007D8B00
void EC::Cutscene::Actor::CollectStepTimes(float prev, float time, std::vector<float>& outTimes)
{
    const ContainsFloat contains = reinterpret_cast<ContainsFloat>(&VectorContains<float>);
    for (unsigned i = 0; i < actions.size(); ++i) {
        if (actions[i]->start >= prev && actions[i]->start <= time &&
            (_ReadWriteBarrier(), !contains(&outTimes, &actions[i]->start)))
            outTimes.push_back(actions[i]->start);

        if (actions[i]->stop >= prev && (_ReadWriteBarrier(), actions[i]->stop <= time) &&
            !contains(&outTimes, &actions[i]->stop))
            outTimes.push_back(actions[i]->stop);

        if (usesPose && transitionLength > 0.0f) {
            float t = transitionDelay + transitionLength;
            if (t >= prev && t <= time && !contains(&outTimes, &t))
                outTimes.push_back(t);
        }

        if (player->state == 5 && actions[i]->vf7()) {
            float t = (int)(prev * 30.0 + 0.5) / 30.0f;
            while (t < prev)
                t += g_secondsPerAnimationFrame;
            while (t < time) {
                if (!contains(&outTimes, &t))
                    outTimes.push_back(t);
                t += g_secondsPerAnimationFrame;
            }
        }
    }
}
