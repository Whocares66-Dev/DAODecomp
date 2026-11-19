namespace GraphicsStructures {
class Object {
public:
    char pad0[0xef];
    bool unkEF;
    bool GetByte_0xEF();
};
}
// FUNCTION: 0x0054F760
bool GraphicsStructures::Object::GetByte_0xEF()
{
    return unkEF;
}
