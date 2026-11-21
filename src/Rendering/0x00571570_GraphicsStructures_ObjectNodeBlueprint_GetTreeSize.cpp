namespace GraphicsStructures {
class ObjectNodeBlueprint;
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    int size() {
        return first == 0 ? 0 : (int)(last - first);
    }
    static T s_default;
    __forceinline T& operator[](unsigned i) { if (!(i < (unsigned)size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned i) { if (i < (unsigned)size()) return (*this)[i]; return s_default; }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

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

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Instantiate() = 0;
    virtual int GetNodeSize() = 0;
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

    char pad0[0xfc - 0x4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    char pad1[0x120 - 0x104];
    void* drawBatch;
};

}

// FUNCTION: 0x00571570
int GraphicsStructures::ObjectNodeBlueprint::GetTreeSize(int arg)
{
    int total = GetNodeSize();
    unsigned i = 0;
    while (i < (unsigned)children.size()) {
        total += children.At(i)->GetTreeSize(arg);
        ++i;
    }
    return total;
}
