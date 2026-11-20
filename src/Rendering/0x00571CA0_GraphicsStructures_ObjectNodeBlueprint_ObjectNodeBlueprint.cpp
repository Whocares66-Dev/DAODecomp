namespace std {
template<class T> class vector {
public:
    void _Tidy();
    int unk0;
    T** first;
    T** last;
    T** end;
    ~vector() { _Tidy(); }
};
template<> class vector<void*> {
public:
    void _Tidy() throw();
    int unk0;
    void** first;
    void** last;
    void** end;
    ~vector() throw() { _Tidy(); }
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return ((T*)first)[n];
    }
    T& At(unsigned index) {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
};
}

namespace GraphicsStructures { class ModelExport; }

class PhysStandIn {
public:
    virtual ~PhysStandIn();
};

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {

struct IMemoryFootprintData {
    float field0_0x0;
    float field1_0x4;
    float field2_0x8;
    float field3_0xc;
};

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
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

    IMemoryFootprintData IMemoryFootprint_data;
    char pad1[0x20 - 0x14];
    float translation[4];
    float scale[4];
    float bindMatrix[16];
    float bindInverseMatrix[16];
    std::wstring name;
    std::wstring name2;
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    unsigned char soundMaterial;
    char pad3[0x10C - 0x109];
    std::vector<GraphicsStructures::ModelExport> exportValues;
    PhysStandIn* physicsDescription;
    void* drawBatch;
};

}

// FUNCTION: 0x00571CA0
GraphicsStructures::ObjectNodeBlueprint::~ObjectNodeBlueprint()
{
    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++) {
        ObjectNodeBlueprint* c = children.At(i);
        if (c) {
            delete c;
        }
    }
    if (physicsDescription) {
        delete physicsDescription;
        physicsDescription = 0;
    }
}
