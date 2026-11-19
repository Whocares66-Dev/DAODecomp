namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
private:
    int pad[7];
};
}

namespace GraphicsStructures {
class ObjectParams {
public:
    ObjectParams(const ObjectParams& source);
    ~ObjectParams();
private:
    int pad[0x23];
};
}

namespace EC {
class ModelPlacementOverrides {
public:
    ModelPlacementOverrides(const ModelPlacementOverrides& other);
    ~ModelPlacementOverrides();
private:
    int pad[0x15];
};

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
    Block24(const Block24& o) {
        unk0 = o.unk0;
        unk4 = o.unk4;
        unk8 = o.unk8;
        unk10 = o.unk10;
        unk14 = o.unk14;
        unk18 = o.unk18;
        unk1C = o.unk1C;
        unk20 = o.unk20;
    }
};

class ModelPlacement {
public:
    ModelPlacement(const ModelPlacement& src);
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

// FUNCTION: 0x005CEE60
EC::ModelPlacement::ModelPlacement(const ModelPlacement& src)
    : unk0(src.unk0), unk24(src.unk24), unk40(src.unk40), overrides(src.overrides), unkB0(src.unkB0) {
    unk13c = src.unk13c;
    unk13d = src.unk13d;
}
