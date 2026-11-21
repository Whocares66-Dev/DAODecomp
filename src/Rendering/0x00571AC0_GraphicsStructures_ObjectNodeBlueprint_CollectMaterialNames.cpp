extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring;
template<class T> class vector {
public:
    T* first;
    T* last;
    int unk8;
    int unkC;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    int size() { if (!first) return 0; return last - first; }
    static T s_default;
    __forceinline T& operator[](unsigned i) { if (!(i < (unsigned)size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned i) { if (i < (unsigned)size()) return (*this)[i]; return s_default; }
};
}

namespace GraphicsStructures {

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
    virtual void CollectMaterialNames(std::vector<std::wstring>* names);
    virtual unsigned char GetUseVariationTint();
    virtual void CollectResourceFootprint(void* collector);

    char pad0[0xFC - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
};

}

// FUNCTION: 0x00571AC0
void GraphicsStructures::ObjectNodeBlueprint::CollectMaterialNames(std::vector<std::wstring>* names)
{
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
        children.At(i)->CollectMaterialNames(names);
}

