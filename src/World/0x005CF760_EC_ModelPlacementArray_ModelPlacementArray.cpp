namespace EC {
class ModelPlacementArray {
public:
    ModelPlacementArray(int count);
    void SetCapacity(unsigned int count);
    void* base;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x005CF760
EC::ModelPlacementArray::ModelPlacementArray(int count)
{
    unk4 = 0;
    unk8 = 0;
    base = 0;
    if (count != 0) {
        SetCapacity(count);
    }
}
