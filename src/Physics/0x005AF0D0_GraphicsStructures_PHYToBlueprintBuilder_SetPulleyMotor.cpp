namespace GraphicsStructures {
struct PHYToBlueprintData {
    char pad0[0xd0];
    float velocityTarget;
    float maxForce;
    bool freeSpin;
};

class PHYToBlueprintBuilder {
public:
    void SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin);
private:
    char pad0[0x28];
    PHYToBlueprintData* data28;
};
}

// FUNCTION: 0x005AF0D0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    if (data28) {
        data28->velocityTarget = velocityTarget;
        data28->maxForce = maxForce;
        data28->freeSpin = freeSpin;
    }
}
