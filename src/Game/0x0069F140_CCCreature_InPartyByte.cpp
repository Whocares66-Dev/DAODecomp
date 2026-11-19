class CCCreature {
public:
    char pad0[0xc95];
    bool unkC95;
    bool InPartyByte();
};
// FUNCTION: 0x0069F140
bool CCCreature::InPartyByte()
{
    return unkC95;
}
