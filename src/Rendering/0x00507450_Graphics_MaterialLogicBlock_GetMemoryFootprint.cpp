extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unk1;

    int Size() {
        if (first == 0) {
            return 0;
        }
        return last - first;
    }

    __forceinline int Count() { int n; if (!first) (volatile int&)n = 0; else (volatile int&)n = Size(); return n; }

    __forceinline T& Checked(unsigned int i) {
        if (!(i < (unsigned)Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned int i) {
        if (first != 0 && i < (unsigned)Size()) return Checked(i);
        return s_default;
    }

    static T s_default;
};
}

namespace Graphics {
class MaterialTechnique {
public:
    virtual ~MaterialTechnique();
    virtual void GetMemoryFootprint(int*, int*);
};

class MaterialLogicBlock {
public:
    virtual ~MaterialLogicBlock();
    virtual void GetMemoryFootprint(int*, int*);
    ECBase::ECDynArray<MaterialLogicBlock*> children;
    MaterialTechnique* technique14;
    bool flag18;
    int unk1C;

    unsigned char TestsPass(void* device);

    MaterialTechnique* SelectTechnique(void* device);
};
}

// FUNCTION: 0x00507450
void Graphics::MaterialLogicBlock::GetMemoryFootprint(int* systemBytes, int* otherBytes) {
    int system, other;
    int i = 0;
    *systemBytes = i;
    *otherBytes = i;
    *systemBytes += sizeof(*this);
    int count;
    count = children.Count();
    for (; i < count; ++i) {
        children[i]->GetMemoryFootprint(&system, &other);
        *systemBytes += system;
        *otherBytes += other;
    }
    if (technique14) {
        technique14->GetMemoryFootprint(&system, &other);
        *systemBytes += system;
        *otherBytes += other;
    }
}
