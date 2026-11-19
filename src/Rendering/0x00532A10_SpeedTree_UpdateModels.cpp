// Candidate for 0x00532A10 SpeedTree::UpdateModels. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {
class SpeedTreeModel {
public:
    void UpdateShaderConstants();
};
}

namespace Core {
class VectorRangeHolder {
public:
    void GetVectorRange(void* outBegin, void* outEnd);
};
}

class SpeedTree {
public:
    void UpdateModels();
private:
    int pad0[0x1f4 / 4];
    Core::VectorRangeHolder vectorRange1F4;
};

// FUNCTION: 0x00532A10
void SpeedTree::UpdateModels()
{
    void* end;
    void* begin;
    vectorRange1F4.GetVectorRange(&begin, &end);
    void** p = (void**)begin;
    void** e = (void**)end;
    for (; p < e; ++p) {
        reinterpret_cast<GraphicsStructures::SpeedTreeModel*>(*p)->UpdateShaderConstants();
    }
}
