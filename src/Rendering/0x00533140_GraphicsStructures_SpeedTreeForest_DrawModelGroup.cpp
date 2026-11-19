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

class SpeedTreeModel {
public:
    int pad0[0x1bc / 4];
    unsigned int flags;
    bool IsEnabled() const;
    bool SelectKind(int kind);
    void DrawInstance(void* instance, void* drawArg);
};

class SpeedTreeInstance {
public:
    int pad0[2];
    unsigned char unk0 : 1;
    bool visible : 1;
    unsigned char rest : 6;
    bool IsVisible();
};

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
