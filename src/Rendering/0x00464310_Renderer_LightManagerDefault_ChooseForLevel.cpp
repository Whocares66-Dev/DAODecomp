namespace Graphics {
class ISceneSubManager {
public:
    virtual ~ISceneSubManager();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object) = 0;
    virtual void vf18();
    virtual void OnObjectRemoved(void* object) = 0;
    virtual void OnObjectEvent(void* object, int kind);
    int kind;
    void* scene;
};
}

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z;
};
}

namespace Renderer {
class LightList {
public:
    int unk0[6];
    int AdvanceGroupFades(void* group, bool atOnce);
    void ChooseFor(void* centre, float radius, void* state, bool layoutChanged, int one, int a, int b, unsigned mask, void* subset);
    ~LightList();
};

class LightManagerDefault : public Graphics::ISceneSubManager {
public:
    virtual ~LightManagerDefault();
    virtual void PrepareFrame();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void OnObjectAdded(void* object);
    virtual void OnObjectRemoved(void* object);
    LightList levelDynamic;
    LightList levelStatic;
    LightList probes;
    LightList ambient;
    LightList figureStatic;
    LightList figureDynamic;
    int pad0[13];
    int lightsStamp;
    int layoutStamp;
    int frameStamp;
    void* LightSubsetOf(void* renderable);
    void SetSunOf(void* state, void* subset, float* p2, float* p3, bool layoutChanged);
    void BoundsOf(void* owner, void* renderable, void* state, float* outCentre, float* outRadius);
    void ChooseForLevel(void** pr, float* p2, float* p3, bool p4, bool p5);
};

// stand-in: the renderable object
class Renderable {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c();
    virtual void vf30(); virtual void vf34(); virtual void* vf38(); virtual void vf3c();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c();
    virtual void vf60(); virtual void vf64(); virtual void* vf68(); virtual int vf6c();
    virtual void vf70(); virtual void vf74(); virtual char vf78();
};

// stand-in: the object returned by vf38
class Owner {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6c();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7c();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8c();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9c();
    virtual void vfa0(); virtual unsigned vfa4(); virtual void vfa8(); virtual void vfac();
    virtual void vfb0(); virtual void vfb4(); virtual void vfb8(); virtual void vfbc();
    virtual void vfc0(); virtual void vfc4(); virtual void vfc8(); virtual void vfcc();
    virtual void vfd0(); virtual void vfd4(); virtual void vfd8(); virtual void vfdc();
    virtual void vfe0(); virtual void vfe4(); virtual void vfe8(); virtual void vfec();
    virtual void vff0(); virtual void vff4(); virtual void vff8(); virtual void vffc();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10c();
    virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11c();
    virtual void vf120(); virtual void vf124(); virtual void vf128(); virtual void vf12c();
    virtual void vf130(); virtual void vf134(); virtual void vf138(); virtual void vf13c();
    virtual void vf140(); virtual void vf144(); virtual void vf148(); virtual void vf14c();
    virtual void vf150(); virtual void vf154(); virtual void vf158(); virtual void vf15c();
    virtual void vf160(); virtual void vf164(); virtual void vf168(); virtual void vf16c();
    virtual void vf170(); virtual void vf174(); virtual void vf178(bool* a, float* b);
};
}

// FUNCTION: 0x00464310
void Renderer::LightManagerDefault::ChooseForLevel(void** pr, float* p2, float* p3, bool p4, bool p5)
{
    Renderable* renderable = (Renderable*)*pr;
    char* state = (char*)renderable->vf68();
    if (state == 0) {
        return;
    }
    if (*(int*)(state + 0x218) != frameStamp) {
        int tmp18;
        int tmp1c;
        float radius;
        Math::Vector4f centre;
        void* subset;
        Owner* owner;
        bool layoutChanged = *(int*)(state + 0x214) != layoutStamp;
        tmp18 = -1;
        owner = (Owner*)renderable->vf38();
        if (owner == 0 || (owner->vfa4() & 0x100000) == 0) {
            tmp1c = renderable->vf6c();
        } else {
            owner->vf178((bool*)&tmp1c, (float*)&tmp18);
        }
        subset = 0;
        if (p5) {
            subset = LightSubsetOf(renderable);
        }
        SetSunOf(state, subset, p2, p3, layoutChanged);
        radius = 0.0f;
        centre.x = 0.0f;
        centre.y = 0.0f;
        centre.z = 0.0f;
        BoundsOf(owner, renderable, state, &centre.x, &radius);
        bool bVar1;
        if (layoutChanged) {
            bVar1 = true;
        } else {
            bVar1 = false;
            if (*(int*)(state + 0x210) != lightsStamp) {
                bVar1 = true;
            }
        }
        char cVar2 = renderable->vf78();
        levelDynamic.ChooseFor(&centre, radius, state, layoutChanged, 1, tmp1c, tmp18, 0xff, 0);
        if (cVar2 == 0 || bVar1) {
            levelStatic.ChooseFor(&centre, radius, state + 0x10, layoutChanged, 0, tmp1c, tmp18, 0xff, subset);
            probes.ChooseFor(&centre, radius, state + 0x20, layoutChanged, 0, tmp1c, tmp18, 0xff, 0);
        } else {
            levelStatic.AdvanceGroupFades(state + 0x10, layoutChanged);
            probes.AdvanceGroupFades(state + 0x20, layoutChanged);
        }
        if (p4) {
            if (bVar1) {
                ambient.ChooseFor(&centre, radius, state + 0x30, layoutChanged, 0, tmp1c, tmp18, 0xff, 0);
            } else {
                ambient.AdvanceGroupFades(state + 0x30, layoutChanged);
            }
        }
        *(int*)(state + 0x210) = lightsStamp;
        *(int*)(state + 0x214) = layoutStamp;
    }
}
