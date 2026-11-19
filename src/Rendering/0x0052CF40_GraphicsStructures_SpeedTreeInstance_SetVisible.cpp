// Candidate for 0x0052CF40 GraphicsStructures::SpeedTreeInstance::SetVisible.

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[2];
    unsigned int flags;
    void SetVisible(bool visible);
};
}

// FUNCTION: 0x0052CF40
void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible) {
        flags |= 2;
        return;
    }
    flags &= 0xfffffffd;
}
