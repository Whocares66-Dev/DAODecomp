#include <math.h>

class MeleeRing {
public:
    char pad0[0x14];
    float degreesPerPlace;
    unsigned int FloorToPlace(float degrees);
};

// FUNCTION: 0x007CAE30
unsigned int MeleeRing::FloorToPlace(float degrees)
{
    unsigned int local;
    float q = degrees / degreesPerPlace;
    float f = (float)floor((double)q);
    local = (unsigned int)f;
    return local;
}
