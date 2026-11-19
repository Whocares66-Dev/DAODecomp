namespace GraphicsStructures {
class Object {
public:
    char pad0[0x1b0];
    int unk1B0;
    int GetFacialAnimationPlayer();
};
}
// FUNCTION: 0x0054F840
int GraphicsStructures::Object::GetFacialAnimationPlayer()
{
    return unk1B0;
}
