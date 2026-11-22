extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    struct iterator {
        vector* container;
        T* ptr;
    };

    vector(unsigned n = 0);
    ~vector() throw();
    iterator insert(iterator where, const T& value);

    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline unsigned capacity() const {
        return first == 0 ? 0 : limit - first;
    }

    __forceinline T* data() {
        if (size() != 0) {
            T* p = first;
            if (p > last)
                _invalid_parameter_noinfo();
            if (p >= last)
                _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }

    __forceinline void push_back(const T& value) {
        if (size() < capacity()) {
            T* p = last;
            *p = value;
            last = p + 1;
        } else {
            iterator where = {this, last};
            if (first > where.ptr)
                _invalid_parameter_noinfo();
            insert(where, value);
        }
    }

    int proxy;
    T* first;
    T* last;
    T* limit;
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {};
}

namespace GraphicsStructures {
class SpeedTreeModel;
class SpeedTreeInstance;

class SpeedTreeForest {
public:
    class ModelGroup {
    public:
        ModelGroup();
        SpeedTreeModel* model;
        ECBase::ECDynArray<SpeedTreeInstance*> instances;
        ECBase::ECDynArray<SpeedTreeInstance*> pendingInstances;
        std::vector<unsigned> thirdList;
        unsigned char anyVisible;
        char pad35[3];
    };

    ModelGroup* GetModelGroup(SpeedTreeModel* model);
    __forceinline void RegisterGroup(ModelGroup* group, SpeedTreeModel* model, ModelGroup* const& entry) {
        group->model = model;
        lastGroup = group;
        modelGroups.push_back(entry);
    }
    char pad0[0x38];
    ECBase::ECDynArray<ModelGroup*> modelGroups;
    char pad48[0x20];
    ModelGroup* lastGroup;
};
}

// FUNCTION: 0x00535ED0
GraphicsStructures::SpeedTreeForest::ModelGroup* GraphicsStructures::SpeedTreeForest::GetModelGroup(SpeedTreeModel* model)
{
    if (lastGroup && lastGroup->model == model)
        return lastGroup;

    unsigned count = modelGroups.size();
    ModelGroup** groups = modelGroups.data();
    for (unsigned i = 0; i < count; ++i) {
        if (groups[i]->model == model) {
            lastGroup = groups[i];
            return lastGroup;
        }
    }

    ModelGroup* group = new ModelGroup;
    RegisterGroup(group, model, group + 0);
    return group;
}

