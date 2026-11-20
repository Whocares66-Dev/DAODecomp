void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(((char*)last - (char*)first) >> 2);
    }
    T& operator[](unsigned int i) {
        if (first == 0 || size() == 0) {
            return s_default;
        }
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
};
}

struct SpeedTreeUnk10 {
    char pad0[0xd28];
    void* unkD28;
};

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    char pad0[0x10];
    SpeedTreeUnk10* unk10;
};

class SpeedTreeForest {
public:
    class ModelGroup {
    public:
        char pad0[8];
        ECBase::ECDynArray<SpeedTreeInstance*> instances;
    };
    void* GetMaterialInstance();
    char pad0[0x3c];
    ECBase::ECDynArray<ModelGroup*> groups;
};
}

// FUNCTION: 0x00531F10
void* GraphicsStructures::SpeedTreeForest::GetMaterialInstance()
{
    if (this->groups.size() != 0) {
        SpeedTreeForest::ModelGroup* g = this->groups[0];
        if (g->instances.size() != 0) {
            SpeedTreeInstance* inst = g->instances[0];
            return inst->unk10->unkD28;
        }
    }
    return 0;
}
