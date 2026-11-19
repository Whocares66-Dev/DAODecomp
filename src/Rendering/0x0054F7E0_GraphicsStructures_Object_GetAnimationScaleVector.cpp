namespace GraphicsStructures {
class Object {
public:
    char pad0[0x290];
    int unk290;
    int* GetAnimationScaleVector();
};
}
// FUNCTION: 0x0054F7E0
int* GraphicsStructures::Object::GetAnimationScaleVector()
{
    return &unk290;
}
