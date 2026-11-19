// Candidate for 0x00572230 GraphicsStructures::ObjectNodeBlueprint::InitNode.
#include <xmmintrin.h>

namespace GraphicsStructures {

struct IMemoryFootprintData {
    float field0_0x0;
    float field1_0x4;
    float field2_0x8;
    float field3_0xc;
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

    void BindExportValues(void* target, void* node);
    void InitNode(void* owner, void* a, void* node, void* b);

    IMemoryFootprintData IMemoryFootprint_data;
    char pad1[0x20 - 0x14];
    float translation[4];
    float scale[4];
};

}

// FUNCTION: 0x00572230
void GraphicsStructures::ObjectNodeBlueprint::InitNode(void* owner, void* a, void* node, void* b)
{
    char* n = (char*)node;
    *(float*)(n + 0xe0) = IMemoryFootprint_data.field0_0x0;
    *(float*)(n + 0xe4) = IMemoryFootprint_data.field1_0x4;
    *(float*)(n + 0xe8) = IMemoryFootprint_data.field2_0x8;
    *(float*)(n + 0xec) = IMemoryFootprint_data.field3_0xc;
    *(__m128*)(n + 0x100) = *(__m128*)translation;
    *(__m128*)(n + 0x110) = *(__m128*)scale;
    *(void**)(n + 0x154) = owner;
    *(unsigned char*)(n + 0x178) = 0;
    BindExportValues(owner, node);
}
