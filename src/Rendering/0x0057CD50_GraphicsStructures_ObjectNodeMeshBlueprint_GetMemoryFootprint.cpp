namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint {
public:
    int pad0[0x144 / 4];
    int unk144;
    int pad1[(0x16c - 0x148) / 4];
    int unk16C;
    void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x0057CD50
void GraphicsStructures::ObjectNodeMeshBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int localA;
    int localB;
    *a = 0;
    *b = 0;
    *a += 0x1d0;
    *a = *a + unk16C * 2;
    *a = *a + unk144 * 2;
    ObjectNodeBlueprint::GetMemoryFootprint(&localA, &localB);
    *a += localA;
    *b += localB;
}
