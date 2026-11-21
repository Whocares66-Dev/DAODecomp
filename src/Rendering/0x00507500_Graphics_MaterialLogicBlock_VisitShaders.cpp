extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    unsigned Size() const { if (!first) return 0; return last - first; }
    __forceinline T& Checked(unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (first && i < Size()) return Checked(i);
        return s_default;
    }
};
}
namespace Graphics {
class MaterialTechnique { public: void VisitShaders(void* visitor); };
class MaterialLogicBlock {
public:
    int unk0;
    ECBase::ECDynArray<MaterialLogicBlock*> children;
    MaterialTechnique* technique14;
    void VisitShaders(void* visitor);
};
}
// FUNCTION: 0x00507500
void Graphics::MaterialLogicBlock::VisitShaders(void* visitor) {
    if (technique14) technique14->VisitShaders(visitor);
    for (unsigned i = 0; i < children.Size(); ++i) {
        children[i]->VisitShaders(visitor);
    }
}
