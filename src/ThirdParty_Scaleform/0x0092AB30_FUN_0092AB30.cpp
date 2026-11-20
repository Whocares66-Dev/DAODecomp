struct ScaleformData {
    char pad0[0x137];
    unsigned char unk137;
    char pad138[8];
    unsigned int unk140;
    void SetPackedValue(unsigned int value);
};

// FUNCTION: 0x0092AB30
void ScaleformData::SetPackedValue(unsigned int value) {
    unk140 = (static_cast<unsigned int>(unk137) << 24) | (value & 0x00ffffff);
}
