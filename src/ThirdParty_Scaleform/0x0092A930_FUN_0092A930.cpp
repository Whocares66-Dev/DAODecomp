struct ScaleformUnknown {
    char pad[0x137];
    unsigned char value;
    float GetValue() const;
};
// Converts the byte at +0x137 to a normalized float using 255.0.\n// FUNCTION: 0x0092A930
float ScaleformUnknown::GetValue() const {
    return (float)value / 255.0f;
}
