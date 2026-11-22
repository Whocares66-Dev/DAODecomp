#include "Math/Sphere.h"

namespace Renderer { class ICuller; }

void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    class iterator {
        T* ptr;
        const vector* container;
    public:
        __forceinline iterator(T* p, const vector* c) {
            if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
            container=c; ptr=p;
        }
        __forceinline T& operator*() const {
            if (container == 0) _invalid_parameter_noinfo();
            if (!(ptr < container->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline iterator begin() { return iterator(first, this); }
    void push_back(const T& v);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline T* GetData() { return size() ? &*begin() : 0; }
};
}
namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    bool IsActive();
    void SetVisible(bool visible);
    int pad0[2];
    union {
        unsigned flags;
        struct { unsigned char active : 1; };
    };
    int padC[(0xf0 - 0xc) / 4];
    Math::Sphere bounds;               // +0xf0
};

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

namespace Renderer {
class ICuller {
public:
    virtual void SetCamera();
    virtual void vf04();
    virtual ~ICuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual void TestObject();
    virtual bool TestSphere(const Math::Vector4f* center, float radius);
};
}

extern float g_cutoffFade;
extern std::vector<unsigned int> g_fadedTreeInstances;
void __cdecl _invalid_parameter_noinfo();

__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return active;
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
    if (!culler->TestSphere(&this->bounds.center, radius)) {
        return false;
    }

    unsigned outer = modelGroups.size();
    SpeedTreeModelGroup** groups = modelGroups.GetData();
    bool any = false;
    bool fade;
    if (!(g_cutoffFade < 1.0f) || unk2C != 0) fade = false;
    else fade = true;
    for (unsigned i = 0; i < outer; ++i) {
        SpeedTreeModelGroup* group = groups[i];
        unsigned inner = group->instances.size();
        SpeedTreeInstance** items = group->instances.GetData();
        groups[i]->anyVisible = 0;
        for (unsigned j = 0; j < inner; ++j) {
            if (items[j]->IsActive()) {
                const Math::Vector4f* center = &items[j]->bounds.center;
                float r = items[j]->bounds.radius;
                if (culler->TestSphere(center, r)) {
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
