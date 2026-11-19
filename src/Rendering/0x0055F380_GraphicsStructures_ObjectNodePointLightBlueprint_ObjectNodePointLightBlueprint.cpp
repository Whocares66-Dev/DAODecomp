namespace std {
template<class T> struct vector { };
struct wstring;
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    ObjectNodeBlueprint();
    virtual void Instantiate() = 0;
    virtual void GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(std::vector<std::wstring>* names);
    virtual unsigned char GetByte_0x1AA();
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
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

namespace GraphicsStructures {
struct ObjectNodePointLightBlueprint_vec4 {
    float x, y, z, w;
    ObjectNodePointLightBlueprint_vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
};

class ObjectNodePointLightBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    ObjectNodePointLightBlueprint();
    virtual ~ObjectNodePointLightBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Instantiate();
    virtual void GetNodeSize();
    virtual void GetUseVariationTint();
    virtual void vf38();
    virtual void vf74();
    int pad0[0x12c / 4];
    ObjectNodePointLightBlueprint_vec4 v130;
    float field_0x140;
    int pad144;
    float field_0x148;
    float field_0x14C;
    float field_0x150;
    int field_0x154;
    int field_0x158;
    bool isStatic;
    bool field_0x15D;
    bool field_0x15E;
    bool useVariationTint;
};
}

// FUNCTION: 0x0055F380
GraphicsStructures::ObjectNodePointLightBlueprint::ObjectNodePointLightBlueprint()
{
    field_0x140 = 0.0f;
    field_0x158 = 0;
    field_0x148 = 0.0f;
    isStatic = false;
    field_0x15D = false;
    field_0x14C = 1.0f;
    useVariationTint = false;
    field_0x150 = 0.0f;
}
