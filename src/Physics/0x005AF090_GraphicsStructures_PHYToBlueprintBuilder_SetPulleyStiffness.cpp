namespace GraphicsStructures {
class PulleyData {
public:
    int pad0[0x31];
    float pulleyStiffness;
};

class PHYToBlueprintBuilder {
public:
    void SetPulleyStiffness(float v);
private:
    int pad0[10];
    PulleyData* unk28;
};
}

// FUNCTION: 0x005AF090
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyStiffness(float v)
{
    if (unk28)
        unk28->pulleyStiffness = v;
}
