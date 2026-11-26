
namespace GraphicsStructures {
class FontGlyphBatch {
public:
    void SetGlyphRects(float *rects);
    int pad0[0x38 / 4];
    float glyphRects[0x800 / 4];
    unsigned int unk838;
};
}

namespace GraphicsStructures {
class ObjectNodePointLightBlueprint {
public:
    int GetNodeSize();
};
}

// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ: code matches exactly (empty-body ctor, base ctor call, vftable store, then member fst; Vector4f color member with default ctor at +0x130). Remaining issue is a NAME: the aux check says ObjectNodeAmbientLightBlueprint's vftable slot 1 (GetMemoryFootprint) at 0x005B3340 is named by the address library as GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetMemoryFootprint, while the packet guesses the AmbientLight name. Not renaming to the EmitterGroup name because the derived class's override name is the truthful one; library probably needs checking at 0x005B3340 (or confirm AmbientLight really shares that folded function).  NAME: 0x005b3340 library name GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetMemoryFootprint may be wrong for the AmbientLight vftable slot 1 (it is the vftable's entry for ObjectNodeAmbientLightBlueprint).

namespace GraphicsStructures {

class ObjectNodeBlueprint {
public:
    ObjectNodeBlueprint();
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
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
};

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
};

class ObjectNodeAmbientLightBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeAmbientLightBlueprint();
    virtual ~ObjectNodeAmbientLightBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Instantiate();
    virtual void GetNodeSize();
    virtual void vf3C();
    virtual void vf78();

    char pad0[0x130 - 0x4];
    Vector4f color;
};

}

namespace GraphicsStructures {
class ObjectNodeLightProbeBlueprint {
public:
    int GetNodeSize();
};
}

// From src/Rendering/0x0055CBF0_GraphicsStructures_FontGlyphBatch_SetGlyphRects.cpp
// FUNCTION: 0x0055CBF0
void GraphicsStructures::FontGlyphBatch::SetGlyphRects(float *rects)
{
    unsigned int counter = 0;
    int o = 0;
    do {
        int j = 0;
        do {
            glyphRects[o * 4 + j] = rects[(unsigned short)counter++];
            j++;
        } while (j < 4);
        o++;
    } while (o < 0x80);
}

// From src/Rendering/0x0055F3E0_GraphicsStructures_ObjectNodePointLightBlueprint_GetNodeSize.cpp
// FUNCTION: 0x0055F3E0
int GraphicsStructures::ObjectNodePointLightBlueprint::GetNodeSize()
{
    return 448;
}

// From src/Rendering/0x0055F410_GraphicsStructures_ObjectNodeAmbientLightBlueprint_ObjectNodeAmbientLightBluepri.cpp
// FUNCTION: 0x0055F410
GraphicsStructures::ObjectNodeAmbientLightBlueprint::ObjectNodeAmbientLightBlueprint()
{
}

// From src/Rendering/0x0055FA90_GraphicsStructures_ObjectNodeLightProbeBlueprint_GetNodeSize.cpp
// FUNCTION: 0x0055FA90
int GraphicsStructures::ObjectNodeLightProbeBlueprint::GetNodeSize()
{
    return 416;
}
