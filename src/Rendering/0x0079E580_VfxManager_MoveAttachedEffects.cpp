class CCVisualEffect;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    vector(unsigned count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(((int)last - (int)first) >> 2);
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned n) : std::vector<T>(n) {}
    __forceinline T& operator[](unsigned i) {
        if (first && i < size())
            return std::vector<T>::operator[](i);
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
class SEffectsHolder {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};
class CCVisualEffect {
public:
    int pad0[0x70/4];
    SEffectsHolder effectsHolder;
    int pad74[(0x440-0x74)/4];
    unsigned char crustBound;
};

class VfxManager {
public:
    void CollectEffectsOfObject(int objectId, std::vector<CCVisualEffect*>* outVector);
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
            AnimBase* anim = list[i]->effectsHolder.GetAnimation();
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
