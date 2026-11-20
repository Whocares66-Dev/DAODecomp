typedef struct {
    char pad[0x137];
    unsigned char unk137;
    char pad138[11];
    unsigned char unk143;
    void FUN_0092B740(float value);
} Object0092B740;
// Clamps a scaled value and stores it in two bytes.
// FUNCTION: 0x0092B740
void Object0092B740::FUN_0092B740(float value) {
    value = value * 255.0;
    float capped = value < 255.0 ? value : 255.0f;
    value = capped < 0.0 ? 0.0f : capped;
    unsigned char result = (unsigned char)(int)value;
    unk137 = result;
    unk143 = result;
}




