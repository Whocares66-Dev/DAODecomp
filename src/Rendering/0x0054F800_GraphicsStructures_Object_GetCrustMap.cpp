namespace GraphicsStructures {
class Object {
public:
    char pad0[0x26c];
    int unk26C;
    int GetCrustMap();
};
}
// FUNCTION: 0x0054F800
int GraphicsStructures::Object::GetCrustMap()
{
    return unk26C;
}
