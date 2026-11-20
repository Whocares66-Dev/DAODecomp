extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
class Elem;
template<class T> class ECDynArray {
public:
    void DeleteAll(bool freeStorage);
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* capacity;
    unsigned Size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned i) {
        if (i < Size()) return (*this)[i];
        return s_default;
    }
};
}
namespace GraphicsStructures {
class SpeedTreeForest {
public:
    class ModelGroup;
    void DeleteAllInstances();
    int pad0[0x38 / 4];
    ECBase::ECDynArray<ModelGroup*> modelGroups;
    int pad1[(0x68 - 0x48) / 4];
    ModelGroup* lastGroup;
};
class SpeedTreeForest::ModelGroup {
public:
    int unk0;
    ECBase::ECDynArray<ECBase::Elem*> instances;
};
}
// FUNCTION: 0x00535E60
void GraphicsStructures::SpeedTreeForest::DeleteAllInstances()
{
    unsigned count = modelGroups.Size();
    ECBase::ECDynArray<ModelGroup*>* vec = &modelGroups;
    unsigned i = 0;
    if (count > 0) {
        do {
            vec->At(i)->instances.DeleteAll(false);
            ++i;
        } while (i < count);
    }
    vec->DeleteAll(false);
    lastGroup = 0;
}

