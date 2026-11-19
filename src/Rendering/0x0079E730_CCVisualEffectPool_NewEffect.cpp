// Candidate for 0x0079E730 CCVisualEffectPool::NewEffect.
#include <new>

class CCVisualEffect {
public:
    CCVisualEffect(int flags);
};

class CCVisualEffectPool {
public:
    CCVisualEffect* Acquire();
    CCVisualEffect* NewEffect();
};

// FUNCTION: 0x0079E730
CCVisualEffect* CCVisualEffectPool::NewEffect()
{
    CCVisualEffect* e = Acquire();
    if (e)
        new (e) CCVisualEffect(-1);
    return e;
}
