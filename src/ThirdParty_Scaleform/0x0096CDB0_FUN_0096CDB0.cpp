class GFxSprite {
public:
    int pad[0xB0 / 4];
    int field_B0;
    void vfunction68(int value);
};

// FUNCTION: 0x0096CDB0
void GFxSprite::vfunction68(int value)
{
    field_B0 = value;
}
