namespace Physics {
class D6Joint {
public:
    char pad0[0x1bc];
    float gearRatio;
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetD6GearRatio(float gearRatio);
private:
    char pad0[0x28];
    Physics::D6Joint* d6;
};
}

// FUNCTION: 0x005AF000
void GraphicsStructures::PHYToBlueprintBuilder::SetD6GearRatio(float gearRatio)
{
    if (d6)
        d6->gearRatio = gearRatio;
}
