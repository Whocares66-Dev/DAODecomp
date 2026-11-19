namespace GraphicsStructures {
class Object {
public:
    char pad0[0x2a4];
    int unk2A4;
    int GetAnimationTask();
};
}
// FUNCTION: 0x0054F660
int GraphicsStructures::Object::GetAnimationTask()
{
    return unk2A4;
}
