#include "EC/ModelPlacementOverrides.h"  // verified class header (tools/adopt.py)
namespace std {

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
