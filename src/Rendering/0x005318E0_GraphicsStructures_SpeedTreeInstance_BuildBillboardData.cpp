namespace GraphicsStructures {
class SpeedTreeModel {
public:
    void FillBillboardInstance(void* instance, void* out);
};

class SpeedTreeInstance {
public:
    int pad0[4];
    SpeedTreeModel* model;
    int pad1[0x40];
    unsigned short billboardId;
    void BuildBillboardData(void* out, unsigned short id);
};
}

// FUNCTION: 0x005318E0
void GraphicsStructures::SpeedTreeInstance::BuildBillboardData(void* out, unsigned short id)
{
    billboardId = id;
    model->FillBillboardInstance(this, out);
}
