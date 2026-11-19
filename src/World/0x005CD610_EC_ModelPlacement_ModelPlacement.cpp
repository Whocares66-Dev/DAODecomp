namespace std {
class wstring {
public:
    ~wstring();
private:
    int pad[7];
};
}

namespace GraphicsStructures {
class ObjectParams {
public:
    ~ObjectParams();
private:
    int pad[0x2c];
};
}

namespace EC {
class ModelPlacementOverrides {
public:
    ~ModelPlacementOverrides();
private:
    int pad[0x15];
};

class ModelPlacement {
public:
    ~ModelPlacement();
private:
    int pad0[9];
    std::wstring unk24;
    std::wstring unk40;
    ModelPlacementOverrides overrides;
    GraphicsStructures::ObjectParams unkB0;
};
}

// FUNCTION: 0x005CD610
EC::ModelPlacement::~ModelPlacement() {
}
