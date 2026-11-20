class GFxASCharacter {
public:
    int pad0[0x8c / 4];
    unsigned short field_0x8c;
    unsigned short vfunction39();
};

// FUNCTION: 0x0091FC80
unsigned short GFxASCharacter::vfunction39() {
    return field_0x8c >> 15;
}
