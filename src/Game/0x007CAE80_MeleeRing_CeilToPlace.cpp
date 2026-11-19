#include <math.h>

class MeleeRing {
public:
    char pad0[0x14];
    float degreesPerPlace;
    unsigned int CeilToPlace(float degrees);
};

// FUNCTION: 0x007CAE80
unsigned int MeleeRing::CeilToPlace(float degrees)
{
    float q = degrees / degreesPerPlace;
    float c = (float)ceil(q);
    return (unsigned int)c;
}
