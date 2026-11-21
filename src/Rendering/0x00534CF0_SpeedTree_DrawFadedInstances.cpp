#include <intrin.h>
// Candidate for 0x00534CF0 SpeedTree::DrawFadedInstances.

struct Vec3 {
    float x;
    float y;
    float z;
};

class Graphics {
public:
    bool SetMaterialOpacity(int id, float opacity);
    char pad0[0x1c];
    char dirty;
};

class MaterialObjectInstance {
    char pad0[0xb4];
public:
    Graphics stateOverride;
};

namespace GraphicsStructures {
class SpeedTreeModel;

class SpeedTreeInstance {
public:
    bool IsVisible();
private:
    char pad0[0x10];
public:
    SpeedTreeModel* model;
};

class SpeedTreeModel {
public:
    bool SelectKind(int kind);
    void DrawInstance(SpeedTreeInstance* instance, void* drawArg);
private:
    char pad0[0xd28];
public:
    MaterialObjectInstance* branchMaterial;
    MaterialObjectInstance* frondMaterial;
    MaterialObjectInstance* leafCardMaterial;
    MaterialObjectInstance* leafMeshMaterial;
};
}

class SpeedTree {
public:
    void SortInstancesFarToNear(float* point);
    static void __cdecl DrawFadedInstances(void* renderContext);
};

class Core {
public:
    template<class T> void GetVectorRange(T** outBegin, T** outEnd);

};

extern Vec3 g_speedTreeCameraPosition;
namespace ECBase { template<class T> class ECDynArray { public: void Clear(bool freeMemory); }; }
extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance*> g_fadedTreeInstances;

using GraphicsStructures::SpeedTreeInstance;
using GraphicsStructures::SpeedTreeModel;

// FUNCTION: 0x00534CF0
void __cdecl SpeedTree::DrawFadedInstances(void* renderContext)
{
    __declspec(align(16)) Vec3 pos;
    pos.x = g_speedTreeCameraPosition.x;
    pos.y = g_speedTreeCameraPosition.y;
    pos.z = g_speedTreeCameraPosition.z;
    reinterpret_cast<SpeedTree*>(&g_fadedTreeInstances)->SortInstancesFarToNear((float*)&pos);

    SpeedTreeInstance** begin;
    SpeedTreeInstance** end;
    reinterpret_cast<Core*>(&g_fadedTreeInstances)->GetVectorRange(&begin, &end);
    SpeedTreeInstance* inst;
    bool visible;
    if (begin >= end) goto finish;

    // Peel the visibility query so VC8 shares the body without loop padding.
    inst = *begin;
    visible = inst->IsVisible();
    goto tested;

    do {
        inst = *begin;
        visible = inst->IsVisible();
tested:
        if (visible) {
            SpeedTreeModel* model = inst->model;
            Graphics* mat;
            if (model->SelectKind(1)) {
                mat = &model->branchMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = 0;
            }
            if (model->SelectKind(2)) {
                Graphics* mat = &model->frondMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = 0;
            }
            if (model->SelectKind(4)) {
                Graphics* mat = &model->leafCardMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = 0;
            }
            if (model->SelectKind(8)) {
                Graphics* mat = &model->leafMeshMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = 0;
            }
        }
        ++begin;
    } while (begin < end);
    // Keep the loop's final comparison separate from the initial range guard.
    _ReadWriteBarrier();
finish:
    g_fadedTreeInstances.Clear(false);
}

