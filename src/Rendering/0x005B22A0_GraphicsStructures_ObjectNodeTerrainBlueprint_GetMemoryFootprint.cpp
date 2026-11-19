namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeTerrainBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* size, int* extra);
private:
    int pad0[81];
    int unk144;
    int pad1[6];
    int unk160;
    int pad2[6];
    int unk17C;
};
}

// FUNCTION: 0x005B22A0
void GraphicsStructures::ObjectNodeTerrainBlueprint::GetMemoryFootprint(int* size, int* extra)
{
    int* piVar2 = size;
    *piVar2 = 0;
    int* piVar3 = extra;
    *piVar3 = 0;
    *piVar2 = *piVar2 + 0x190;
    *piVar2 = *piVar2 + unk144 * 2;
    *piVar2 = *piVar2 + unk160 * 2;
    *piVar2 = *piVar2 + unk17C * 2;
    ObjectNodeBlueprint::GetMemoryFootprint(reinterpret_cast<int*>(&size), reinterpret_cast<int*>(&extra));
    *piVar2 = *piVar2 + (int)size;
    *piVar3 = *piVar3 + (int)extra;
}
