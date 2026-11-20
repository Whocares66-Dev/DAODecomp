// Sets or clears bit 0x40 of the flag byte at +0x133.
class GFxUnnamed {
public:
    char pad0[0x133];
    unsigned char flags133;
    void SetFlag40(bool on);
};

// FUNCTION: 0x0092A840
void GFxUnnamed::SetFlag40(bool on)
{
    if (on) {
        flags133 |= 0x40;
        return;
    }
    flags133 &= 0xbf;
}
