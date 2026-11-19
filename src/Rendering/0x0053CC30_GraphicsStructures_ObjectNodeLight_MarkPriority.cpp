namespace GraphicsStructures {
class ObjectNodeLight {
public:
    char pad0[0x14];
    bool unk14;
    void MarkPriority();
};
}
// FUNCTION: 0x0053CC30
void GraphicsStructures::ObjectNodeLight::MarkPriority()
{
    unk14 = true;
}
