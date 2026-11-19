namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[7];
};
}

namespace GraphicsStructures {
class ObjectParams {
public:
    ObjectParams();
    ~ObjectParams();
private:
    int pad[0x23];
};
}

namespace EC {
struct Block24 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    Block24() {
        unk0 = 0.0f;
        unk4 = 0.0f;
        unk8 = 0.0f;
        unk10 = 0.0f;
        unk14 = 0.0f;
        unk18 = 0.0f;
        unk1C = 1.0f;
        unk20 = 1.0f;
    }
};

struct Vec4Arg {
    float x, y, z, w;
    Vec4Arg() {}
    Vec4Arg(const Vec4Arg& o) {}
};

class ModelPlacementOverrides {
public:
    ModelPlacementOverrides(Vec4Arg a);
    ~ModelPlacementOverrides();
private:
    int pad[0x15];
};

class ModelPlacement {
public:
    ModelPlacement();
    ~ModelPlacement();
private:
    Block24 unk0;
    std::wstring unk24;
    std::wstring unk40;
    ModelPlacementOverrides overrides;
    GraphicsStructures::ObjectParams unkB0;
    unsigned char unk13c;
    unsigned char unk13d;
};
}

// FUNCTION: 0x005CE8A0
EC::ModelPlacement::ModelPlacement() : overrides(EC::Vec4Arg()) {
    unk13c = 0;
    unk13d = 0;
}
