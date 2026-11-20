// Sets or clears bit 0x20 of the flag byte at +0x133.
class GFxUnnamed {
public:
    char pad0[0x133];
    unsigned char flags133;
    void SetFlag20(bool on);
};

// FUNCTION: 0x0092A820
void GFxUnnamed::SetFlag20(bool on)
{
    if (on) {
        flags133 |= 0x20;
        return;
    }
    flags133 &= 0xdf;
}
