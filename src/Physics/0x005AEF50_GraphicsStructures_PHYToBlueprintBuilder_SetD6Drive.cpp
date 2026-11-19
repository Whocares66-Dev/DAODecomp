namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping, float forceLimit);
private:
    int pad0[10];
    int data28;
};
}

struct D6DriveData {
    unsigned int driveType;
    float spring;
    float damping;
    float forceLimit;
};

// FUNCTION: 0x005AEF50
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping, float forceLimit)
{
    int base = data28;
    if (base != 0) {
        D6DriveData* d;
        switch (index) {
        case 0: d = (D6DriveData*)(base + 0x108); break;
        case 1: d = (D6DriveData*)(base + 0x118); break;
        case 2: d = (D6DriveData*)(base + 0x128); break;
        case 3: d = (D6DriveData*)(base + 0x138); break;
        case 4: d = (D6DriveData*)(base + 0x148); break;
        case 5: d = (D6DriveData*)(base + 0x158); break;
        default: return;
        }
        d->spring = spring;
        d->driveType = driveType;
        d->damping = damping;
        d->forceLimit = forceLimit;
    }
}
