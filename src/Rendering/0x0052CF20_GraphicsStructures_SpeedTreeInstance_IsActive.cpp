namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    char pad0[0x8];
    unsigned char unk8 : 1;
    bool IsActive();
};
}
// FUNCTION: 0x0052CF20
bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return unk8;
}
