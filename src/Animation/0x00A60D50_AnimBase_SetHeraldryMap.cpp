#include "ECBase/ECString.h"
#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void** PtrVector_AtOrDefault(unsigned int index);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
};


}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(const void* name, const void* resourceName);
};
}

class VfObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance* vf18();
};

class AnimModelLods {
public:
    char pad0[4];
    void* field4;
};

class HeraldryTexture {
public:
    char pad0[0x14];
    int field14;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;

    bool SetHeraldryMap(unsigned char index, void* texture);
};

// The parameter name is the caller's temporary, built before the material is reached (no /GS buffer cookie).
static __forceinline void SetHeraldryTexture(const ECBase::ECString& name, std::vector<void*>& list, unsigned int index,
                                             void* texture)
{
    void** p = list.PtrVector_AtOrDefault(index);
    ((VfObject*)*p)->vf18()->SetTextureParameter(&name, texture);
}

// FUNCTION: 0x00A60D50
bool AnimBase::SetHeraldryMap(unsigned char index, void* texture)
{
    if (index < 3 && ((HeraldryTexture*)texture)->field14 != 0 && modelLods->field4 != 0) {
        std::vector<void*> local38(0);
        void* model = modelLods->field4;
        ((void (__thiscall*)(void*, int, std::vector<void*>*))(*(void***)model)[26])(model, 1, &local38);
        unsigned int count = local38.first == 0 ? 0 : (unsigned int)(local38.last - local38.first);
        if (index < count) {
            SetHeraldryTexture(L"mml_tHeraldryMap", local38, index, texture);
        }
    }
    return true;
}
