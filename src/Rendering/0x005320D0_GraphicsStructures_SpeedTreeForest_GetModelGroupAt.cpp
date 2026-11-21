extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* capacity;
    static T s_default;
    __forceinline unsigned Size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& At(unsigned i) {
        if (i < Size()) return (*this)[i];
        return s_default;
    }
};
}
namespace GraphicsStructures {
class SpeedTreeForest {
public:
    class ModelGroup;
    ModelGroup* GetModelGroupAt(unsigned index);
    int pad0[0x38 / 4];
    ECBase::ECDynArray<ModelGroup*> modelGroups;
};
}
// FUNCTION: 0x005320D0
GraphicsStructures::SpeedTreeForest::ModelGroup* GraphicsStructures::SpeedTreeForest::GetModelGroupAt(unsigned index)
{
    if (index >= modelGroups.Size()) return 0;
    return modelGroups.At(index);
}

