namespace GraphicsStructures {
class PHYToBlueprintData {
public:
    char pad0[0x1b0];
    unsigned int projectionMode;
    float distance;
    float angle;
};

class PHYToBlueprintBuilder {
public:
    void SetD6Projection(unsigned int projectionMode, float distance, float angle);
private:
    char pad0[0x28];
    PHYToBlueprintData* data28;
};
}

// FUNCTION: 0x005AEFD0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Projection(unsigned int projectionMode, float distance, float angle)
{
    if (data28) {
        data28->projectionMode = projectionMode;
        data28->distance = distance;
        data28->angle = angle;
    }
}
