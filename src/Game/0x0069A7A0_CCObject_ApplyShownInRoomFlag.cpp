#include "CCObject.h"
#include "VfxManager.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/Object.h"

template<> inline __declspec(noinline) void std::vector<Graphics::IBaseObject*>::_Tidy() {
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0; _Mylast = 0; _Myend = 0;
}
template<> inline __declspec(noinline) void std::vector<CCVisualEffect*>::_Tidy() {
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0; _Mylast = 0; _Myend = 0;
}
template<> inline ECBase::ECDynArray<Graphics::IBaseObject*>::~ECDynArray() {}
template<> inline ECBase::ECDynArray<CCVisualEffect*>::~ECDynArray() {}
template<> void std::vector<Graphics::IBaseObject*>::push_back(Graphics::IBaseObject* const&);

// FUNCTION: 0x0069A7A0
void CCObject::ApplyShownInRoomFlag()
{
    bool shown = GetShownInRoom();
    ECBase::ECDynArray<Graphics::IBaseObject*> models(0);
    AppendModelObjects(reinterpret_cast<std::vector<unsigned int>*>(&models));
    ECBase::ECDynArray<CCVisualEffect*> effects(0);
    unsigned int objectId = CGameObject_data.Get();
    VfxManager::Get()->CollectEffectsOfObject(objectId, &effects);
    for (unsigned int i = 0; i < effects.size(); ++i) {
        CCVisualEffect* effect = effects[i];
        if (effect != 0) {
            SEffectsHolder* holder = reinterpret_cast<SEffectsHolder*>(reinterpret_cast<char*>(effect) + 0x70);
            AnimBase* anim = holder->GetAnimation();
            if (anim != 0) {
                models.Add(anim->modelLods->currentModel);
            }
        }
    }
    for (unsigned int i = 0; i < models.size(); ++i) {
        if (models[i] != 0) {
            if (shown) {
                models[i]->SetFlagBits(1);
            } else {
                models[i]->ClearFlagBits(1);
            }
        }
    }
}
