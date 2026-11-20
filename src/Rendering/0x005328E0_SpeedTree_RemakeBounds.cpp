namespace GraphicsStructures {
class SpeedTreeInstance;
namespace SpeedTreeForest {
class ModelGroup;
}
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {
class AABB {
public:
    int pad0[0x114 / 4];
    float unk114;
    float unk118;
    int pad1;
    float unk120;
    float unk124;
    float unk128;
    void UpdateCenter();
};
}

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

namespace GraphicsStructures {
namespace SpeedTreeForest {
class ModelGroup {
public:
    int pad0[2];
    ECBase::ECDynArray<SpeedTreeInstance*> instances;
};
}
}

class SpeedTree {
public:
    void RemakeBounds();
    void GrowBoundsByInstance(GraphicsStructures::SpeedTreeInstance* inst);
private:
    int pad0[0x3c / 4];
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*> groups;
    int pad1[(0x4a0 - 0x44) / 4];
    union {
        Math::AABB bounds;
        struct {
            int pad2[0x110 / 4];
            float unk5B0;
        };
    };
};

// FUNCTION: 0x005328E0
void SpeedTree::RemakeBounds()
{
    float hi = 1000000.0f;
    float lo = -1000000.0f;
    unk5B0 = hi;
    Math::AABB* box = &bounds;
    box->unk114 = hi;
    box->unk118 = hi;
    box->UpdateCenter();
    box->unk120 = lo;
    box->unk124 = lo;
    box->unk128 = lo;
    box->UpdateCenter();

    for (unsigned int i = 0; i < groups.size(); ++i) {
        GraphicsStructures::SpeedTreeForest::ModelGroup* grp = *groups.At(i);
        for (unsigned int j = 0; j < grp->instances.size(); ++j) {
            GrowBoundsByInstance(*grp->instances.At(j));
        }
    }
}
