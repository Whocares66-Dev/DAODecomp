#include "EffectVectorStorage.h"
class CCVisualEffect;
template<> std::vector<CCVisualEffect*>::vector(size_type);
template<> __declspec(nothrow) void std::vector<CCVisualEffect*>::_Tidy();
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class CCVisualEffect;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray : public EffectVectorStorage<T> {
public:
    ECDynArray(unsigned n) : EffectVectorStorage<T>(n) {}
    __forceinline unsigned size() const {
        return _Myfirst == 0 ? 0 : (unsigned)(((int)_Mylast - (int)_Myfirst) >> 2);
    }
    __forceinline T& operator[](unsigned i) {
        if (_Myfirst && i < size()) {
            if (!(i < size())) _invalid_parameter_noinfo();
            return _Myfirst[i];
        }
        return s_default;
    }
    static T s_default;
};
}

namespace GraphicsStructures { class Object; class CrustHookMap; }
namespace Graphics {
class IBaseObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual int vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual GraphicsStructures::CrustHookMap* GetCrustMap();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual bool AttachEffectObject(IBaseObject* effect);
    virtual void DetachEffectObject(IBaseObject* effect);
};
}
namespace GraphicsStructures {
class Object {
public:
    int pad0[2];
    Graphics::IBaseObject objectInterface;
};
class CrustHookMap {
public:
    int pad0[5];
    Object* followedObject;
};
}
class AnimModelLods {
public:
    int unk0;
    Graphics::IBaseObject* currentModel;
};
class AnimBase {
public:
    int pad0[6];
    AnimModelLods* modelLods;
};
class CCVisualEffect {
public:
    int pad0[0x70/4];
    unsigned char effectsHolder[4]; // SEffectsHolder subobject at 0x70; abstract in the verified header.
    int pad74[(0x440-0x74)/4];
    unsigned char crustBound;
};

class VfxManager {
public:
    void CollectEffectsOfObject(int objectId, EffectVectorStorage<CCVisualEffect*>* outVector);
    void MoveAttachedEffects(GraphicsStructures::Object* fromObject, GraphicsStructures::Object* toObject);
};

// FUNCTION: 0x0079E580
void VfxManager::MoveAttachedEffects(GraphicsStructures::Object* fromObject, GraphicsStructures::Object* toObject)
{
    unsigned i = 0;
    ECBase::ECDynArray<CCVisualEffect*> list(0);
    Graphics::IBaseObject* from = &fromObject->objectInterface;
    CollectEffectsOfObject(from->vf3C(), &list);
    for (; i < list.size(); ++i) {
        if (list[i]->crustBound == 1) {
            AnimBase* anim = (AnimBase*)reinterpret_cast<SEffectsHolder*>(list[i]->effectsHolder)->GetAnimation();
            if (anim != 0) {
                Graphics::IBaseObject* model = anim->modelLods->currentModel;
                if (model != 0) {
                    GraphicsStructures::CrustHookMap* crust = model->GetCrustMap();
                    if (crust != 0 && crust->followedObject == fromObject) {
                        fromObject->objectInterface.DetachEffectObject(model);
                        toObject->objectInterface.AttachEffectObject(model);
                    }
                }
            }
        }
    }
}
