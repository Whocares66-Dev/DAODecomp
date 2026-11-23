#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace GraphicsStructures {
class SpeedTreeModel { public: int pad0[0x1c8/4]; ECBase::ECString name; };
class SpeedTreeLibrary {
public:
    int pad0[0x1f4/4];
    std::vector<SpeedTreeModel*> models;
    SpeedTreeModel* FindModelByName(const ECBase::ECString& name);
};
}
template<class T> static __forceinline T* VectorData(std::vector<T>& values) {
    if (!values.empty()) return &*values.begin();
    return 0;
}
// FUNCTION: 0x00532E60
GraphicsStructures::SpeedTreeModel* GraphicsStructures::SpeedTreeLibrary::FindModelByName(const ECBase::ECString& name) {
    unsigned count = models.size();
    SpeedTreeModel** base = VectorData(models);
    for (unsigned i = 0; i < count; ++i) {
        ECBase::ECString* modelName = &base[i]->name;
        if (modelName->EqualsNoCase(const_cast<ECBase::ECString*>(&name))) return base[i];
    }
    return 0;
}








