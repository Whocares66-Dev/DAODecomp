#include "SEffectsHolder.h"

struct AnimBase {
    void GetOrientation(void* out);
};

class CProjectile {
public:
    char pad0[0x70];
    char holder[sizeof(SEffectsHolder)];
    void* GetModelRotation(void* out);
};

// FUNCTION: 0x007E6D80
void* CProjectile::GetModelRotation(void* out)
{
    reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(holder)->GetAnimation())->GetOrientation(out);
    return out;
}
