#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeForest.h"  // verified class header (tools/adopt.py)
#include "Graphics/GraphicsDriver.h"

struct SpeedTreeUnk10 {
    char pad0[0xd28];
    void* unkD28;
};

class SpeedTree {
public:
    void* GetMaterialInstance();
    char pad0[0x38];
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*> groups;
};

class VirtualSink { public: virtual void vf00(); virtual void vf04(); virtual void vf02(int count); };
class Obj5F0 { public: virtual ~Obj5F0(); virtual void vf04(); virtual void vf08(VirtualSink*,void*,int); };
class CoreRange {
public:
    int unk0;
    int* first;
    int* last;
    int* capacity;
    template<class T> __declspec(noinline) void GetVectorRange(T** begin, T** end);
};

template<class T> __declspec(noinline) void CoreRange::GetVectorRange(T** begin, T** end) {
    if (first != last) { *begin = (T*)first; *end = (T*)last; }
    else { *begin = 0; *end = 0; }
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    static D3DGraphicsDriverManager* Get();
};
}

namespace GraphicsStructures {
__declspec(noinline) void SpeedTreeInstance::WriteBillboardLod(void* vertices)
{
    float* v = (float*)vertices;
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}

 }
class SpeedTreeForest {
public:
    typedef GraphicsStructures::SpeedTreeForest::ModelGroup ModelGroup;
    unsigned int GetModelGroupCount();
    ModelGroup* GetModelGroupAt(unsigned int index);
    void DrawBillboards(void* context, bool perFrame);
    char pad0[0x30];
    int unk30;
    char pad1[0x5E0 - 0x34];
    void* unk5E0;
    void* unk5E4;
    VirtualSink* sink;
    char pad2[4];
    Obj5F0* unk5F0;
};

extern bool g_captureMovie;
extern bool g_inUmbraDepthPass;

namespace GraphicsStructures {
class SpeedTreeModel;


class SpeedTreeForestState {
public:
    typedef GraphicsStructures::SpeedTreeForest::ModelGroup ModelGroup;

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

// From src/Rendering/0x00531F10_GraphicsStructures_SpeedTreeForest_GetMaterialInstance.cpp
// FUNCTION: 0x00531F10
void* SpeedTree::GetMaterialInstance()
{
    if (this->groups.size() != 0) {
        GraphicsStructures::SpeedTreeForest::ModelGroup* g = this->groups[0];
        if (g->instances.size() != 0) {
            GraphicsStructures::SpeedTreeInstance* inst = g->instances[0];
            return reinterpret_cast<SpeedTreeUnk10*>(inst->model)->unkD28;
        }
    }
    return 0;
}

// From src/Rendering/0x00532A50_GraphicsStructures_SpeedTreeForest_DrawBillboards.cpp
// FUNCTION: 0x00532A50
void SpeedTreeForest::DrawBillboards(void* context, bool perFrame)
{
    if (g_captureMovie) {
        return;
    }
    if (g_inUmbraDepthPass) {
        return;
    }
    if (this->sink == 0) {
        return;
    }
    int count = 0;
    if (perFrame) {
        for (unsigned int i = 0; i < GetModelGroupCount(); ++i) {
            ModelGroup* g = GetModelGroupAt(i);
            if (*(unsigned char*)((char*)g->model + 0xD58) == 0) {
                count += (((CoreRange*)&g->thirdList)->first == 0) ? 0 : (((CoreRange*)&g->thirdList)->last - ((CoreRange*)&g->thirdList)->first);
            }
        }
        if (count > 0) {
            D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
            if (this->unk5E4 != 0) {
                unsigned short* out = (unsigned short*)dev->LockBuffer( this->unk5E4, 0, count * 12, 1);
                int ib = (int)dev->LockBuffer( this->unk5E0, 0, 0, 1);
                for (unsigned int k = 0; k < GetModelGroupCount(); ++k) {
                    ModelGroup* g = GetModelGroupAt(k);
                    if (*(unsigned char*)((char*)g->model + 0xD58) == 0) {
                        GraphicsStructures::SpeedTreeInstance** begin;
                        GraphicsStructures::SpeedTreeInstance** end;
                        ((CoreRange*)&g->thirdList)->GetVectorRange(&begin, &end);

                        GraphicsStructures::SpeedTreeInstance** pEnd = end;
                        while (begin < pEnd) {
                            unsigned short v = (*begin)->billboardId;
                            *out++ = v;
                            *out++ = v + 1;
                            *out++ = v + 2;
                            *out++ = v;
                            *out++ = v + 2;
                            *out++ = v + 3;
                            (*begin)->WriteBillboardLod((void*)((unsigned int)v * 0x50 + ib));
                            ++begin;
                        }

                    }
                }
                dev->UnlockBuffer( this->unk5E0);
                dev->UnlockBuffer( this->unk5E4);
            }
        }
    }
    else {
        count = this->unk30;
    }
    if (0 < count) {
        sink->vf02(count * 6);
        unk5F0->vf08(sink, context, 1);
    }
}

// From src/Rendering/0x00535ED0_GraphicsStructures_SpeedTreeForest_GetModelGroup.cpp
// FUNCTION: 0x00535ED0
GraphicsStructures::SpeedTreeForest::ModelGroup* GraphicsStructures::SpeedTreeForestState::GetModelGroup(SpeedTreeModel* model)
{
    if (lastGroup && lastGroup->model == model)
        return lastGroup;

    unsigned count = modelGroups.size();
    ModelGroup** groups = modelGroups.Begin();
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
