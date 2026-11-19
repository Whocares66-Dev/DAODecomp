class CreaturePropertySimple {
public:
    char pad0[0x4c];
    float unk4C;
    float GetBase();
};
// FUNCTION: 0x00795A10
float CreaturePropertySimple::GetBase()
{
    return unk4C;
}
