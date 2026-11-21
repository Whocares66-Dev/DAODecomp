#include <intrin.h>
namespace std {
template<class T> struct vector { void push_back(const T& value); };
}
struct SpeedTreeInstance { int pad0[4]; void* model; };
class SpeedTree { public: void GrowBoundsByInstance(SpeedTreeInstance* instance); };
namespace GraphicsStructures {
class SpeedTreeForest : public SpeedTree {
public:
    struct ModelGroup { int unk0; std::vector<unsigned int> members; };
    void AddInstance(SpeedTreeInstance* __restrict instance);
    ModelGroup* GetModelGroup(void* model);
};
}
// FUNCTION: 0x005370A0
void GraphicsStructures::SpeedTreeForest::AddInstance(SpeedTreeInstance* __restrict instance)
{
    const unsigned int* __restrict value = (const unsigned int*)&instance;
    void* p = instance;
    if (p) {
        GrowBoundsByInstance(static_cast<SpeedTreeInstance*>(p));
        p = static_cast<SpeedTreeInstance*>(p)->model;
        ModelGroup* group = GetModelGroup(p);

        group->members.push_back(*value);
        _ReadWriteBarrier();
    }
}





