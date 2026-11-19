namespace GraphicsStructures {
class Object {
public:
    char pad0[0x258];
    int unk258;
    int GetFlags();
};
}
// FUNCTION: 0x0054F850
int GraphicsStructures::Object::GetFlags()
{
    return unk258;
}
