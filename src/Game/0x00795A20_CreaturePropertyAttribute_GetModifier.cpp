class CreaturePropertyAttribute {
public:
    char pad0[0x54];
    float unk54;
    float GetModifier();
};
// FUNCTION: 0x00795A20
float CreaturePropertyAttribute::GetModifier()
{
    return unk54;
}
