namespace GraphicsStructures {
class Object {
public:
    char pad0[0x25c];
    int unk25C;
    int GetScene();
};
}
// FUNCTION: 0x0054F610
int GraphicsStructures::Object::GetScene()
{
    return unk25C;
}
