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
    bool ValidatePasses();
};

class MaterialLogicBlock {
public:
    int unk0;
    ECBase::ECDynArray<MaterialLogicBlock*> children;
    MaterialTechnique* technique14;
    bool flag18;
    int unk1C;

    unsigned char TestsPass(void* device);

    MaterialTechnique* SelectTechnique(void* device);
};
}

// FUNCTION: 0x005073C0
Graphics::MaterialTechnique* Graphics::MaterialLogicBlock::SelectTechnique(void* device)
{
    if (!TestsPass(device)) {
        return 0;
    }
    if (technique14 != 0) {
        bool ok = technique14->ValidatePasses();
        if (ok == 0) {
            flag18 = ok;
            return 0;
        }
        return technique14;
    }
    unsigned int count = children.Size();
    for (unsigned int i = 0; i < count; ++i) {
        MaterialLogicBlock* child = children[i];
        MaterialTechnique* r = child->SelectTechnique(device);
        if (r != 0) {
            return r;
        }
    }
    flag18 = false;
    return 0;
}
