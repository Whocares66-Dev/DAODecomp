#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
#include "Math/AABB.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
class SpeedTreeInstance;
namespace SpeedTreeForest {
class ModelGroup;
}
}

extern "C" void __cdecl _invalid_parameter_noinfo();


namespace ECBase {
template<class T> struct ECDynArray {
    T* begin;
    T* end;
    static T s_default;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
};
}


class SpeedTree {
public:
    void RemakeBounds();
    void GrowBoundsByInstance(GraphicsStructures::SpeedTreeInstance* inst);
private:
    int pad0[0x3c / 4];
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*> groups;
    int pad1[(0x4a0 - 0x44) / 4];
    Math::AABB bounds;
};

// FUNCTION: 0x005328E0
void SpeedTree::RemakeBounds()
{
    float hi = 1000000.0f;
    float lo = -1000000.0f;
    bounds.min.x = hi;
    Math::AABB* box = &bounds;
    box->min.y = hi;
    box->min.z = hi;
    box->UpdateCenter();
    box->max.x = lo;
    box->max.y = lo;
    box->max.z = lo;
    box->UpdateCenter();

    for (unsigned int i = 0; i < groups.size(); ++i) {
        GraphicsStructures::SpeedTreeForest::ModelGroup* grp = *groups.At(i);
        // VC8 vector storage: first and last follow the container proxy.
        for (unsigned int j = 0; j < reinterpret_cast<ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance*>*>(&grp->instances.pad[1])->size(); ++j) {
            GrowBoundsByInstance(*reinterpret_cast<ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance*>*>(&grp->instances.pad[1])->At(j));
        }
    }
}
