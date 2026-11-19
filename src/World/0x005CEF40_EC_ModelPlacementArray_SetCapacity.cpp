namespace EC {
class __declspec(align(16)) ModelPlacement {
public:
    ModelPlacement();
    ~ModelPlacement();
    void* operator=(void* other);
    int pad[0x50];
};

class ModelPlacementArray {
public:
    void SetCapacity(unsigned int count);
    ModelPlacement* base;
    unsigned int count;
    unsigned int unk8;
};
}

// FUNCTION: 0x005CEF40
void EC::ModelPlacementArray::SetCapacity(unsigned int newCount)
{
    EC::ModelPlacement* old = base;
    unk8 = newCount;
    base = new EC::ModelPlacement[newCount];
    for (unsigned int i = 0; i < count; ++i) {
        base[i].operator=(&old[i]);
    }
    if (old != 0) {
        delete[] old;
    }
}
