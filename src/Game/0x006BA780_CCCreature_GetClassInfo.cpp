class CCCreature {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x006BA780
int CCCreature::GetClassInfo()
{
    return StaticClassInfo();
}
