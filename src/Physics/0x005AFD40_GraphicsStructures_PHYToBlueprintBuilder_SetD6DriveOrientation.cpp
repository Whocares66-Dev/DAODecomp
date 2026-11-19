class PHYToBlueprintData {
public:
    int pad0[96];
    float d6Orientation[4];
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetD6DriveOrientation(const float* orientation);
private:
    int pad0[10];
    PHYToBlueprintData* data28;
};
}

// FUNCTION: 0x005AFD40
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveOrientation(const float* orientation)
{
    PHYToBlueprintData* d = data28;
    if (d) {
        const float* s = orientation;
        d->d6Orientation[0] = s[0];
        d->d6Orientation[1] = s[1];
        d->d6Orientation[2] = s[2];
        d->d6Orientation[3] = s[3];
    }
}
