#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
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

class SpeedTree {
public:
    void* GetMaterialInstance();
    char pad0[0x3c];
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*> groups;
};

// FUNCTION: 0x00531F10
void* SpeedTree::GetMaterialInstance()
{
    if (this->groups.size() != 0) {
        GraphicsStructures::SpeedTreeForest::ModelGroup* g = this->groups[0];
        if (reinterpret_cast<ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance*>*>(&g->instances.pad[1])->size() != 0) {
            GraphicsStructures::SpeedTreeInstance* inst = (*reinterpret_cast<ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance*>*>(&g->instances.pad[1]))[0];
            return reinterpret_cast<SpeedTreeUnk10*>(inst->model)->unkD28;
        }
    }
    return 0;
}
