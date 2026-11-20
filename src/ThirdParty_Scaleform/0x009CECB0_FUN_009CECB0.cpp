struct GradientColor {
    unsigned value;
    __forceinline GradientColor(const GradientColor& other) : value(other.value) {}
    __forceinline bool operator!=(GradientColor rhs) const { return value != rhs.value; }
};

struct GradientRecord {
    unsigned char unk0;
    GradientColor unk4;

    __forceinline GradientRecord(const GradientRecord& source)
        : unk0(source.unk0), unk4(source.unk4) {}

    __forceinline bool operator!=(const GradientRecord& rhs) const {
        return unk0 != rhs.unk0 || unk4 != rhs.unk4;
    }
};

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int baseData[3];
};

class GFxGradientData : public GRefCountBaseImpl {
public:
    unsigned char unk10;
    unsigned char unk11;
    unsigned short unk12;
    GradientRecord* unk14;
    float unk18;

    bool FUN_009CECB0(const GFxGradientData& other) const;
};

// Compares gradient metadata and the position and color of each gradient record.
// FUNCTION: 0x009CECB0
bool GFxGradientData::FUN_009CECB0(const GFxGradientData& other) const {
    if (unk12 != other.unk12 || unk11 != other.unk11 ||
        unk18 != other.unk18 || unk10 != other.unk10)
        return false;

    for (unsigned i = 0; i < unk12; ++i) {
        if (unk14[i] != other.unk14[i])
            return false;
    }
    return true;
}

