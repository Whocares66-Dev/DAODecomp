// Candidate for 0x00571990 GraphicsStructures::ObjectNodeBlueprint::GetMemoryFootprint.

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T& At(unsigned index) {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
};
}

namespace std {
template<class T> class vector {
public:
    static T s_default;
};
}

namespace GraphicsStructures {
struct ModelExport { int pad[5]; int len; int pad2[4]; };
struct ExportVec {
    int pad0;
    ModelExport* first;
    ModelExport* last;
    int size() const { return first == 0 ? 0 : (int)(last - first); }
    ModelExport& operator[](unsigned n) {
        if (!(n < (unsigned)size())) _invalid_parameter_noinfo();
        return first[n];
    }
    ModelExport& At(unsigned i) {
        if (i < (unsigned)size()) {
            return (*this)[i];
        }
        return std::vector<ModelExport>::s_default;
    }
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

    char pad0[0xD4 - 4];
    int unkD4;
    char pad1[0xF0 - 0xD8];
    int unkF0;
    char pad2[0xF8 - 0xF4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    char pad3[0x10C - 0x104];
    ExportVec exports;
};

}

// FUNCTION: 0x00571990
void GraphicsStructures::ObjectNodeBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int* total = a;
    *a = 0;
    *b = 0;
    *a = *a + unkD4 * 2;
    *a = *a + unkF0 * 2;
    int count = children.size();
    for (int i = 0; i < count; ++i) {
        int ca, cb;
        children.At(i)->GetMemoryFootprint(&ca, &cb);
        *total += ca;
        *b += cb;
    }
    int ecount = exports.size();
    for (int j = 0; j < ecount; ++j) {
        const ModelExport& e = exports.At(j);
        *total += e.len * 2 + 0x28;
    }
}
