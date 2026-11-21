#include <intrin.h>


extern "C" int atexit(void (__cdecl* func)(void));
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    void resize(unsigned int n);
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        T* p = _Myfirst + i;
        // Preserve the address calculation across the element read.
        _ReadWriteBarrier();
        return *p;
    }
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

namespace GraphicsStructures { struct ObjectNode { virtual ~ObjectNode(); int pad[(0x180-4)/4]; }; }
namespace Graphics { struct IRenderableNode { virtual ~IRenderableNode(); }; }

namespace GraphicsStructures {
struct ObjectNodeWeapontrail : ObjectNode, Graphics::IRenderableNode {
    int pad2[(0x1c0 - 0x184) / 4];
    bool active;
    bool visible;
    bool fading;
    bool finished;
    int pad3[(0x1d4 - 0x1c4) / 4];
    float fadeTime;

    void SetActive(bool on)
    {
        if (active != on) {
            finished = false;
            active = on;
            visible = on;
            fading = !on;
            if (fading)
                fadeTime = 0.0f;
        }
    }
};

}

namespace GraphicsStructures {
struct Object {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64();
    virtual void GetNodesOfKind(int type, std::vector<Graphics::IRenderableNode*>* out);
};

}
struct AnimModelLods { int pad; GraphicsStructures::Object* gfx; };
struct AnimBase { int pad[6]; AnimModelLods* modelLods; };

struct SEffectsHolder {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class CProjectile {
public:
    int pad0[0x70 / 4];
    SEffectsHolder fx;
    int pad1[(0x480 - 0x74) / 4];
    int attachedVfxHandle;

    void SetWeaponTrailsActive(bool active);
};

// FUNCTION: 0x007E7FC0
void CProjectile::SetWeaponTrailsActive(bool active)
{
    if (attachedVfxHandle == -1) {
        GraphicsStructures::Object* gfx = fx.GetAnimation()->modelLods->gfx;
        if (gfx != 0) {
            static std::vector<Graphics::IRenderableNode*> s_trailObjects(0);
            s_trailObjects.resize(0);
            gfx->GetNodesOfKind(0x15, &s_trailObjects);
            for (unsigned int i = 0; i < s_trailObjects.size(); ++i) {
                GraphicsStructures::ObjectNodeWeapontrail* trail = static_cast<GraphicsStructures::ObjectNodeWeapontrail*>(s_trailObjects[i]);
                trail->SetActive(active);
            }
        }
    }
}
