#include "EC/Cutscene/Actor/Action.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<> __forceinline EC::Cutscene::Actor::Action*& ECBase::ECDynArray<EC::Cutscene::Actor::Action*>::operator[](unsigned i) {
    if (i < size()) return std::vector<EC::Cutscene::Actor::Action*>::operator[](i);
    _ReadWriteBarrier();
    return s_default;
}
namespace EC { namespace Cutscene {
template<class T> int __fastcall VectorContains(std::vector<T>*, void*, const T*);
// The linked specialization receives the vector in ECX and the value on the stack.
typedef bool (__thiscall *ContainsFloat)(std::vector<float>*, const float*);
}}
template<> std::vector<float>::iterator std::vector<float>::insert(iterator, const float&);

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

        if (player->state == 5 && (unsigned char)actions[i]->WantsSubsteps()) {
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
