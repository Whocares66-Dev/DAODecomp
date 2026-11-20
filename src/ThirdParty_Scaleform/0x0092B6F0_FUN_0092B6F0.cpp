struct ScaleformObject { int pad[0x134/4]; unsigned char pad134[2]; unsigned char field; void FUN_0092B6F0(float); };
// FUNCTION: 0x0092B6F0
void ScaleformObject::FUN_0092B6F0(float value) {
    double scaled = value * 16.0 + 0.5;
    unsigned int result = (unsigned int)scaled;
    if (result >= 255) result = 255;
    field = (unsigned char)result;
}

