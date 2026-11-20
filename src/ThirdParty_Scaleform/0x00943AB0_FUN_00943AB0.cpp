class GFxStaticTextCharacter {
public:
    char pad0[0x13c];
    unsigned char flags13c;
    void vfunction27(bool on, int unused);
};

// FUNCTION: 0x00943AB0
void GFxStaticTextCharacter::vfunction27(bool on, int unused)
{
    if (on) {
        flags13c |= 2;
        return;
    }
    flags13c &= 0xfd;
}
