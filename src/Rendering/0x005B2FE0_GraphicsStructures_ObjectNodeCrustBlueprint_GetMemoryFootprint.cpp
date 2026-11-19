namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};
class ObjectNodeCrustBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* size, int* extra);
};
}

// FUNCTION: 0x005B2FE0
void GraphicsStructures::ObjectNodeCrustBlueprint::GetMemoryFootprint(int* size, int* extra)
{
    int* piVar1 = size;
    int* piVar2 = extra;
    int** pa = &size;
    int** pb = &extra;
    *piVar1 = 0;
    *piVar2 = 0;
    *piVar1 += 0x140;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)pa, (int*)pb);
    *piVar1 += (int)size;
    *piVar2 += (int)extra;
}
