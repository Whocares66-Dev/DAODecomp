// Candidate for 0x0058C0F0 GraphicsStructures::ObjectNodeWeapontrailBlueprint::~ObjectNodeWeapontrailBlueprint.

namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace GraphicsStructures {

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
    virtual void Instantiate(void* a);
    virtual void GetNodeSize(void* a);
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode(void* a);
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(std::wstring* names);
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
    int pad0[0x134 / 4];
};

class ObjectNodeWeapontrailBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeWeapontrailBlueprint();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
    virtual void Instantiate(void* a);
    virtual void GetNodeSize(void* a);
    virtual unsigned char GetUseVariationTint();
    std::wstring unk138;
    std::wstring unk154;
};

}

// FUNCTION: 0x0058C0F0
GraphicsStructures::ObjectNodeWeapontrailBlueprint::~ObjectNodeWeapontrailBlueprint()
{
}
