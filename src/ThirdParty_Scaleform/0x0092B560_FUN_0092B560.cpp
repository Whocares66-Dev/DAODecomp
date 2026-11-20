struct GFxThing { char pad[0x130]; unsigned char unk130; void Set(float value); };
// FUNCTION: 0x0092B560
// Scales a float by 16, rounds it down after adding 0.5, clamps to 255, and stores one byte at +0x130.
void GFxThing::Set(float value) {
    unsigned long rounded = (unsigned long)(value * 16.0 + 0.5);
    if (rounded >= 0xff) rounded = 0xff;
    unk130 = (unsigned char)rounded;
}
