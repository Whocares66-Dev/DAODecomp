class PHYToBlueprintData {
public:
    char pad0[0xb8];
    float revoluteVelocityTarget;
    float revoluteMaxForce;
    bool revoluteFreeSpin;
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin);
private:
    int pad0[7];
    void* unk1C;
    int unk20;
    int unk24;
    PHYToBlueprintData* data28;
    int unk2C;
};
}

// FUNCTION: 0x005AF150
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    if (data28 != 0) {
        data28->revoluteVelocityTarget = velocityTarget;
        data28->revoluteMaxForce = maxForce;
        data28->revoluteFreeSpin = freeSpin;
    }
}
