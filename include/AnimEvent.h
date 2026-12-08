#pragma once
// The animation event record handed to OnAnimEvent* handlers.
struct AnimationEvent
{
    int type;
    double time; // +0x08
    char pad10[4];
    unsigned int owner; // +0x14
    const wchar_t *name;
    const wchar_t *value;

    AnimationEvent()
    {
    }
    int GetAnimationId(); // 0x00694C40
    AnimationEvent(unsigned int owner, const wchar_t *name, double time, const wchar_t *value, int type)
        : type(type), time(time), owner(owner), name(name), value(value)
    {
    }
};
typedef char AnimationEvent_size[sizeof(AnimationEvent) == 0x20 ? 1 : -1];
typedef AnimationEvent AnimEvent;
