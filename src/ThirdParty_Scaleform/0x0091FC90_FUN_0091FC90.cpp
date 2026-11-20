class GFxASCharacter {
public:
    int pad0[31];
    int unk7C;
    void vfunction8(int value);
};
void FUN_0097B020();

// FUNCTION: 0x0091FC90
void GFxASCharacter::vfunction8(int value)
{
    unk7C = value;
    FUN_0097B020();
}
