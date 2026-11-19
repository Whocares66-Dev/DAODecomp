namespace GraphicsStructures {
class Object {
public:
    char pad0[0x240];
    int unk240;
    int GetSimulatableUserData();
};
}
// FUNCTION: 0x0054F600
int GraphicsStructures::Object::GetSimulatableUserData()
{
    return unk240;
}
