namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual void* slot0();
    virtual void* slot1();
    virtual void* slot2();
    virtual void* slot3(void* p);
    static GraphicsStructuresManager* Get();
};
}

namespace EC {
class ModelPlacement {
public:
    static void* CreateObject(void* placement);
private:
    int pad0[0x2c];
    int unkB0;
    int pad1[4];
    int unkC4;
};
}

// FUNCTION: 0x005CC5D0
void* EC::ModelPlacement::CreateObject(void* placement) {
    ModelPlacement* self = (ModelPlacement*)placement;
    void* result = 0;
    if (self->unkC4 != 0) {
        GraphicsStructures::GraphicsStructuresManager* m = GraphicsStructures::GraphicsStructuresManager::Get();
        result = m->slot3(&self->unkB0);
    }
    return result;
}
