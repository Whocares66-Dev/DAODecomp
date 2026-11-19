namespace GraphicsStructures {
class Object {
public:
    char pad0[0x27c];
    int unk27C;
    int* GetMorphSafePointer();
};
}
// FUNCTION: 0x0054F7F0
int* GraphicsStructures::Object::GetMorphSafePointer()
{
    return &unk27C;
}
