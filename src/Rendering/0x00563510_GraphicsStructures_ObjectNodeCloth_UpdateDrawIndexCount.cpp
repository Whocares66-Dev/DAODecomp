#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {



class DrawBatch {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Submit(int value);
};

struct ClothSourceLevel2 {
    int pad0[0x24 / 4];
    int* value24;
};

struct ClothSourceLevel1 {
    int pad0[8 / 4];
    ClothSourceLevel2* level2;
};

class ObjectNodeCloth {
public:
    void UpdateDrawIndexCount();
private:
    int pad0[0x254 / 4];
    ClothSourceLevel1* drawSource;
};

}

// FUNCTION: 0x00563510
void GraphicsStructures::ObjectNodeCloth::UpdateDrawIndexCount()
{
    if (drawSource != 0) {
        ObjectNode* node = reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0x180);
        DrawBatch* batch = static_cast<DrawBatch*>(node->GetDrawBatch());
        batch->Submit(*drawSource->level2->value24);
    }
}
