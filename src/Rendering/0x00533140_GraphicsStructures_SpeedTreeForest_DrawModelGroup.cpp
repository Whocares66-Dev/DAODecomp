// SpeedTreeInstance.h declares only the billboard operation on SpeedTreeModel.
// Supply the remaining method declarations here until the model header owns them.
#define FillBillboardInstance(out, instance) \
    FillBillboardInstance(out, instance); \
    bool IsEnabled() const; \
    bool SelectKind(int kind); \
    void DrawInstance(void* instanceData, void* drawArg)
#include "GraphicsStructures/SpeedTreeInstance.h"
#undef FillBillboardInstance
namespace std {
template<class T> class vector {
public:
    void* begin();
    unsigned size() const {
        return first == 0 ? 0 : (last - first) >> 2;
    }
    int unk0;
    int first;
    int last;
};
}

namespace GraphicsStructures {

struct SpeedTreeModelGroup {
    SpeedTreeModel* model;
    char pad0[0x14 - 4];
    std::vector<void*> instances;
};

class SpeedTreeForest {
public:
    static void __stdcall DrawModelGroup(void* context, SpeedTreeModelGroup* group, int kind);
};

}

__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsVisible()
{
    return visible;
}

__declspec(noinline) bool GraphicsStructures::SpeedTreeModel::IsEnabled() const
{
    const unsigned flags = *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x1bc);
    unsigned char r = (unsigned char)(flags >> 0x1a);
    r = ~r;
    r = r & 1;
    return r;
}

// FUNCTION: 0x00533140
void __stdcall GraphicsStructures::SpeedTreeForest::DrawModelGroup(void* context, SpeedTreeModelGroup* group, int kind)
{
    if (group != 0 && group->model->IsEnabled()) {
        unsigned count = group->instances.size();
        void** base = static_cast<void**>(group->instances.begin());
        if (group->model->SelectKind(kind)) {
            unsigned i = 0;
            if (count > 0) {
                do {
                    SpeedTreeInstance* inst = static_cast<SpeedTreeInstance*>(base[i]);
                    if (inst->IsVisible())
                        group->model->DrawInstance(inst, context);
                    ++i;
                } while (i < count);
            }
        }
    }
}

