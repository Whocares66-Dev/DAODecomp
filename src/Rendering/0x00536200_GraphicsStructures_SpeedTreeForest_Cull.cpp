#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#include "Renderer/ICuller.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "Math/Sphere.h"


void __cdecl _invalid_parameter_noinfo();
template<class T> __forceinline T* GetData(ECBase::ECDynArray<T>& a) { return a.size() ? &*a.begin() : 0; }
// push_back is a function of its own in the exe (0x0049D170, folded across element types).
namespace std { template<> void vector<unsigned int>::push_back(const unsigned int&); }
namespace GraphicsStructures {
class SpeedTreeModelGroup {
public:
    int unk0;
    ECBase::ECDynArray<SpeedTreeInstance*> instances;
    int pad1[(0x34 - 0x14) / 4];
    unsigned char anyVisible;        // +0x34
};

class SpeedTreeForest {
public:
    bool Cull(Renderer::ICuller* culler);
    int pad0[0x2c / 4];
    unsigned char unk2C;
    char pad1[0x38 - 0x2d];
    ECBase::ECDynArray<SpeedTreeModelGroup*> modelGroups;
    int pad2[(0x110 - 0x48) / 4];
    Math::Sphere bounds;              // +0x110
};
}

extern float g_cutoffFade;
extern std::vector<unsigned int> g_fadedTreeInstances;
void __cdecl _invalid_parameter_noinfo();

__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return unk8;
}
__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible) {
        flags |= 2;
        return;
    }
    flags &= ~2u;
}

// FUNCTION: 0x00536200
bool GraphicsStructures::SpeedTreeForest::Cull(Renderer::ICuller* culler)
{
    float radius = this->bounds.radius;
    if (!culler->TestSphere((float*)&this->bounds.center, radius)) {
        return false;
    }

    unsigned outer = modelGroups.size();
    SpeedTreeModelGroup** groups = GetData(modelGroups);
    bool any = false;
    bool fade;
    if (!(g_cutoffFade < 1.0f) || unk2C != 0) fade = false;
    else fade = true;
    for (unsigned i = 0; i < outer; ++i) {
        SpeedTreeModelGroup* group = groups[i];
        unsigned inner = group->instances.size();
        SpeedTreeInstance** items = GetData(group->instances);
        groups[i]->anyVisible = 0;
        for (unsigned j = 0; j < inner; ++j) {
            if (items[j]->IsActive()) {
                const Math::Vector4f* center = &items[j]->sphereCenter;
                float r = items[j]->size;
                if (culler->TestSphere((float*)center, r)) {
                    SpeedTreeInstance* instance = items[j];
                    instance->SetVisible(true);
                    if (fade) {
                        unsigned int tmp = (unsigned int)instance;
                        g_fadedTreeInstances.push_back(tmp);
                    }
                    groups[i]->anyVisible = 1;
                    any = true;
                } else items[j]->SetVisible(false);
            }
        }
    }
    return any;
}
