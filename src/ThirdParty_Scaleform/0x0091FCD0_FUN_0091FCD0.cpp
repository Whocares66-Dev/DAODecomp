class GFxASCharacter {
public:
    char pad0[0x8c];
    unsigned char flags;
    unsigned char vfunction4();
};

// FUNCTION: 0x0091FCD0
unsigned char GFxASCharacter::vfunction4() {
    return flags & 1;
}
