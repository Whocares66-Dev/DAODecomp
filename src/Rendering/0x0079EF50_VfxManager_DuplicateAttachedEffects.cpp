#include "EffectVectorStorage.h"
class CCVisualEffect;
template<> std::vector<CCVisualEffect*>::vector(size_type);
template<> __declspec(nothrow) void std::vector<CCVisualEffect*>::_Tidy();
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "VisualEffectParams.h"  // verified class header (tools/adopt.py)
class CCVisualEffect;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray : public EffectVectorStorage<T> {
public:
    ECDynArray(unsigned n) : EffectVectorStorage<T>(n) {}
    __forceinline unsigned size() const {
        return _Myfirst == 0 ? 0 : (unsigned)(((int)_Mylast - (int)_Myfirst) >> 2);
    }
    __forceinline T& CheckedElement(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (_Myfirst && i < size())
            return CheckedElement(i);
        return s_default;
    }
    T* At(unsigned int);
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
    unsigned char effectsHolder[sizeof(SEffectsHolder)];
    int pad78[(0x440-0x70-sizeof(SEffectsHolder))/4];
    unsigned char crustBound;
    char pad441[11];
    unsigned int unk44C;
};

// VC8 passes the vector in ECX and the reference aggregate on the stack.
template<class T> struct StackReference { const T& value; };
template<class T> __forceinline StackReference<T> MakeStackReference(const T& value) {
    StackReference<T> key = { value };
    return key;
}
namespace Core {
template<class T> bool __fastcall VectorContains(const EffectVectorStorage<T>& values, StackReference<T> key);
}

// Preserve the local initialization and scoped buffer cleanup using the header layout.
struct ScopedVisualEffectParams : VisualEffectParams {
    void FreeBuffer_0xC();
    ScopedVisualEffectParams() { f0 = 0; owner = -1; scale = 1.0f; tint = 0; }
    ~ScopedVisualEffectParams() { FreeBuffer_0xC(); }
};



class VfxManager {
public:
    static VfxManager* Get();
    void CollectEffectsOfObject(int objectId, EffectVectorStorage<CCVisualEffect*>* outVector);
    int Place(void* a, int id, int b, int c, int d, int e);
    void DuplicateAttachedEffects(GraphicsStructures::Object* fromObject, GraphicsStructures::Object* toObject, int param, EffectVectorStorage<unsigned int>* idFilter);
};

// FUNCTION: 0x0079EF50
void VfxManager::DuplicateAttachedEffects(GraphicsStructures::Object* fromObject, GraphicsStructures::Object* toObject, int param, EffectVectorStorage<unsigned int>* idFilter)
{
    ECBase::ECDynArray<CCVisualEffect*> list(0);
    CollectEffectsOfObject(fromObject->objectInterface.vf3C(), &list);
    int savedParam = param;
    unsigned int idx = 0;
    for (;;) {
        unsigned int count = list._Myfirst ? (unsigned int)(((char*)list._Mylast - (char*)list._Myfirst) >> 2) : 0;
        if (idx >= count) {
            return;
        }
        if (idFilter == 0 || (param = list[idx]->unk44C,
            Core::VectorContains(*idFilter, MakeStackReference((unsigned int&)param)))) {
            CCVisualEffect* e = list[idx];
            if (e->crustBound == 1) {
                AnimBase* anim = (AnimBase*)((SEffectsHolder*)list[idx]->effectsHolder)->GetAnimation();
                if (anim != 0) {
                    Graphics::IBaseObject* model = anim->modelLods->currentModel;
                    if (model != 0) {
                        GraphicsStructures::CrustHookMap* crust = model->GetCrustMap();
                        if (crust != 0 && crust->followedObject == fromObject) {
                            ScopedVisualEffectParams stub;
                            CCVisualEffect* effect = *list.At(idx);
                            stub.f0 = effect->unk44C;
                            stub.owner = savedParam;
                            int target = toObject ? (int)&toObject->objectInterface : 0;
                            VfxManager::Get()->Place(&stub, -1, 2, 0, 0, target);
                        }
                    }
                }
            }
        }
        idx++;
    }
}
