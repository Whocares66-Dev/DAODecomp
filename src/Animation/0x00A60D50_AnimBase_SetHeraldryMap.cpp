#include "VC8VectorAccess.h"
#include <vector>
#include "Graphics/MaterialObjectInstance.h"
#include "AnimModelLods.h"
#include "AnimBase.h"
#include "ECBase/ECString.h"
#include <windows.h>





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


class HeraldryTexture {
public:
    char pad0[0x14];
    int field14;
};


// The parameter name is the caller's temporary, built before the material is reached (no /GS buffer cookie).
static __forceinline void SetHeraldryTexture(const ECBase::ECString& name, ECBase::ECDynArray<void*>& list, unsigned int index,
                                             void* texture)
{
    void** p = list.PtrVector_AtOrDefault(index);
    ((VfObject*)*p)->vf18()->SetTextureParameter(name, *(const ECBase::ECString*)texture);
}

// FUNCTION: 0x00A60D50
bool AnimBase::SetHeraldryMap(unsigned char index, void* texture)
{
    if (index < 3 && !((const ECBase::ECString*)texture)->empty() && modelLods->currentModel != 0) {
        ECBase::ECDynArray<void*> local38(0);
        void* model = modelLods->currentModel;
        ((void (__thiscall*)(void*, int, std::vector<void*>*))(*(void***)model)[26])(model, 1, &local38);
        unsigned int count = local38.InlineSize();
        if (index < count) {
            SetHeraldryTexture(L"mml_tHeraldryMap", local38, index, texture);
        }
    }
    return true;
}
