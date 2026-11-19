// Candidate for 0x0055F400 GraphicsStructures::ObjectNodePointLightBlueprint::~ObjectNodePointLightBlueprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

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
class ObjectNodePointLightBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    virtual ~ObjectNodePointLightBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Instantiate();
    virtual void GetNodeSize();
    virtual void GetUseVariationTint();
    virtual void vf38();
    virtual void vf74();
};
}

// FUNCTION: 0x0055F400
GraphicsStructures::ObjectNodePointLightBlueprint::~ObjectNodePointLightBlueprint() {
}
