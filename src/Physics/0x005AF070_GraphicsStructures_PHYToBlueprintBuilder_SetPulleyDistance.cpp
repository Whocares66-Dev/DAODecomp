namespace Physics {
class PulleyData {
public:
    char pad0[0xc0];
    float pulleyDistance;
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetPulleyDistance(float distance);
private:
    char pad0[0x28];
    Physics::PulleyData* pulley;
};
}

// FUNCTION: 0x005AF070
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyDistance(float distance)
{
    if (pulley)
        pulley->pulleyDistance = distance;
}
