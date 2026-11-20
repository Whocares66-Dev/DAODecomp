struct GFxThing { char pad[0x131]; unsigned char unk131; void FUN_0092B5B0(float value); };
// Scales and rounds a float, clamps it to 255, and stores the result.
// FUNCTION: 0x0092B5B0
void GFxThing::FUN_0092B5B0(float value) {
    unsigned long rounded = (unsigned long)(value * 16.0 + 0.5);
    if (rounded >= 0xff) rounded = 0xff;
    unk131 = (unsigned char)rounded;
}
