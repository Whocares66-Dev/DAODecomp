// Candidate for 0x00586400 GraphicsStructures::ClothWind::SetStrength.

namespace GraphicsStructures {
class ClothWind {
public:
    char pad0[0x18];
    float strength;
    char pad1[0x52 - 0x18 - 4];
    bool scaleStrengthByWorldWind;
    char pad2[0x58 - 0x53];
    float worldWindStrength;
    char pad3[0x60 - 0x5c];
    float currentStrength;
    void SetStrength(float strength);
};
}

// FUNCTION: 0x00586400
void GraphicsStructures::ClothWind::SetStrength(float strength)
{
    this->strength = strength;
    this->currentStrength = strength;
    if (scaleStrengthByWorldWind) {
        this->currentStrength = strength * this->worldWindStrength;
    }
}
