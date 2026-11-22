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
template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key);
}

struct Stub {
    unsigned int value;
    int param;
    float scale;
    int zero;
    void FreeBuffer_0xC();
    Stub() : value(0), param(-1), scale(1.0f), zero(0) {}
    ~Stub() { FreeBuffer_0xC(); }
};



class VfxManager {
public:
    static VfxManager* Get();
    void CollectEffectsOfObject(int objectId, std::vector<CCVisualEffect*>* outVector);
    int Place(void* a, int id, int b, int c, int d, int e);
    void DuplicateAttachedEffects(GraphicsStructures::Object* fromObject, GraphicsStructures::Object* toObject, int param, std::vector<unsigned int>* idFilter);
};

// FUNCTION: 0x0079EF50
void VfxManager::DuplicateAttachedEffects(GraphicsStructures::Object* fromObject, GraphicsStructures::Object* toObject, int param, std::vector<unsigned int>* idFilter)
{
    ECBase::ECDynArray<CCVisualEffect*> list(0);
    CollectEffectsOfObject(fromObject->objectInterface.vf3C(), &list);
    int savedParam = param;
    unsigned int idx = 0;
    for (;;) {
        unsigned int count = list.first ? (unsigned int)(((char*)list.last - (char*)list.first) >> 2) : 0;
        if (idx >= count) {
            return;
        }
        if (idFilter == 0 || (param = list[idx]->unk44C,
            Core::VectorContains(*idFilter, MakeStackReference((unsigned int&)param)))) {
            CCVisualEffect* e = list[idx];
            if (e->crustBound == 1) {
                AnimBase* anim = list[idx]->effectsHolder.GetAnimation();
                if (anim != 0) {
                    Graphics::IBaseObject* model = anim->modelLods->currentModel;
                    if (model != 0) {
                        GraphicsStructures::CrustHookMap* crust = model->GetCrustMap();
                        if (crust != 0 && crust->followedObject == fromObject) {
                            Stub stub;
                            CCVisualEffect* effect = *list.At(idx);
                            stub.value = effect->unk44C;
                            stub.param = savedParam;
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
