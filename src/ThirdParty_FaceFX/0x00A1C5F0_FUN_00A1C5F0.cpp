struct FaceFxCopy20 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    int unk10;
    FaceFxCopy20& operator=(const FaceFxCopy20& other);
};

// FUNCTION: 0x00A1C5F0
FaceFxCopy20& FaceFxCopy20::operator=(const FaceFxCopy20& other) {
    if (this != &other) {
        unk0 = other.unk0;
        unk4 = other.unk4;
        unk8 = other.unk8;
        unkC = other.unkC;
        unk10 = other.unk10;
    }
    return *this;
}
