#pragma once
// The animation event record handed to OnAnimEvent* handlers.
struct AnimEvent
{
    int type;
    double time; // +0x08
    char pad10[4];
    unsigned int owner; // +0x14
    const wchar_t *name;
    const wchar_t *value;

    AnimEvent()
    {
    }
    int GetAnimationId(); // 0x00694C40
    AnimEvent(unsigned int owner, const wchar_t *name, double time, const wchar_t *value, int type)
        : type(type), time(time), owner(owner), name(name), value(value)
    {
    }
};
typedef char AnimEvent_size[sizeof(AnimEvent) == 0x20 ? 1 : -1];
