namespace GraphicsStructures {

class SpeedTreeInstance {
public:
    SpeedTreeInstance(void* model, int id);
private:
    int pad0[0x130 / 4];
};

class SpeedTreeModel {
public:
    int pad0[0x1e8 / 4];
    int instanceCount;
    void* CreateInstance();
};

// FUNCTION: 0x00532830
void* SpeedTreeModel::CreateInstance()
{
    SpeedTreeInstance* p = new SpeedTreeInstance(this, instanceCount);
    instanceCount = instanceCount + 1;
    return p;
}

}
