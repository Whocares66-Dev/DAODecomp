#include "CreatureProperty.h"
#include "DerivedFunctionality.h"

namespace Math {
    float __cdecl Clamp(float value, float maximum, float minimum);
}

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    virtual float GetTotal();
    float base;
    float baseAsCleared;
};

// FUNCTION: 0x0079C6D0
float CreaturePropertySimple::GetTotal()
{
    float lo = this->minimum;
    float hi = this->maximum;
    return Math::Clamp(DerivedFunctionality::Evaluate() + this->base, hi, lo);
}
