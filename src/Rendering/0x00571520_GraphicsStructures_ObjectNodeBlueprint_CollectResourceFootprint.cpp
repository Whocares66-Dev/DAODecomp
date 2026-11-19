namespace GraphicsStructures {

class DrawBatchStandIn {
public:
    virtual ~DrawBatchStandIn();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(void* collector);
};

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Instantiate() = 0;
    virtual void GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual unsigned char GetUseVariationTint();
    virtual void CollectResourceFootprint(void* collector);

    char pad0[0x120 - 4];
    void* drawBatch;
};

}

// FUNCTION: 0x00571520
void GraphicsStructures::ObjectNodeBlueprint::CollectResourceFootprint(void* collector)
{
    if (drawBatch) {
        ((DrawBatchStandIn*)drawBatch)->vf38(collector);
    }
}
