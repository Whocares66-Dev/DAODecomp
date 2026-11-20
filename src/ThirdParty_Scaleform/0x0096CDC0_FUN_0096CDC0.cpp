struct GFxSprite {
    char pad[0x1c8];
    unsigned char field_0x1C8;
    unsigned char vfunction75();
};
// FUNCTION: 0x0096CDC0
unsigned char GFxSprite::vfunction75() { return (field_0x1C8 >> 1) & 1; }
