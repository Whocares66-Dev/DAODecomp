extern "C" void _invalid_parameter_noinfo();
namespace std {
template<class T> class allocator;
template<class T, class A> class _Vector_iterator {
public:
    const void* _Mycont; T* _Myptr;
    _Vector_iterator(T* p, const void* owner);
};
}
// Complete declarations absent from the verified header without replacing its types.
#define player player; char pad154[0x450 - 0x154]; bool usesPose; char pad451[0x4D0 - 0x451]; float transitionLength; float poseSpeed; float transitionDelay; char pad4DC[0x518 - 0x4DC]; ECBase::ECDynArray<Action*> actions; void CollectStepTimes(float prev, float time, std::vector<float>& outTimes)
#define resize(n) resize(n); typedef _Vector_iterator<T, allocator<T> > iterator; iterator insert(iterator where, const T& value); unsigned int capacity() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Myend - _Myfirst); } T* _Ufill(T* p, unsigned count, const T& value) { *p = value; return p + count; } iterator end() { return iterator(_Mylast, this); } void push_back(const T& value) { if (size() < capacity()) _Mylast = _Ufill(_Mylast, 1, value); else insert(end(), value); }
#include "EC/Cutscene/Actor/Action.h"
#undef resize
#undef player
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T, class A> inline std::_Vector_iterator<T,A>::_Vector_iterator(T* p, const void* owner) {
    if (!(owner != 0 && ((const std::vector<T>*)owner)->_Myfirst <= p && p <= ((const std::vector<T>*)owner)->_Mylast)) _invalid_parameter_noinfo();
    _Mycont = owner; _Myptr = p;
}
template<> __forceinline EC::Cutscene::Actor::Action*& std::vector<EC::Cutscene::Actor::Action*>::operator[](unsigned i) {
    if (!(i < size())) _invalid_parameter_noinfo();
    return _Myfirst[i];
}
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

        if (player->pad0[0x94 / 4] == 5 && (unsigned char)actions[i]->WantsSubsteps()) {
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
