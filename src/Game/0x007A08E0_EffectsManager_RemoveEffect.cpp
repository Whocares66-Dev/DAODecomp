#include "EffectsManager.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "CameraControllerExplore.h"
#include "ECBase/ECDynArray.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

template<> inline __declspec(noinline) void std::vector<CGameEffect*>::_Tidy()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

template<> ECBase::ECDynArray<CGameEffect*>::ECDynArray(const ECBase::ECDynArray<CGameEffect*>& other);
template<> __forceinline ECBase::ECDynArray<CGameEffect*>::~ECDynArray() {}

// FUNCTION: 0x007A08E0
int EffectsManager::RemoveEffect(SEffectsHolder* holder, CGameEffect* effect)
{
    if (effect != 0) {
        int type = effect->effectType;
        if (effect->engineParams.GetFlag(3)) {
            GameModeController* __restrict mode = g_clientExoApp->gameModeController;
            CameraControllerBase* camera = mode->cameraController;
            camera->SetObjectFollowed(holder->Get(), false);
        }
        if (unsigned(type) - 1 <= 10 && removeHandlers[type])
            return (this->*removeHandlers[type])(holder, effect);

        RaiseRemoveEffect(holder, effect);
        holder->SEffectsHolder_OnSyncEffectRemoved(effect);
        if (effect->effectType == 0x415 && !holder->HasTopDeathEffect(false) &&
            !holder->HasSimulateDeath(false)) {
            holder->SEffectsHolder_OnRevive();
        }
        if (type == 0x3f8) {
            EffectList* list = holder->vf08();
            if (list) {
                ECBase::ECDynArray<CGameEffect*> effects(list->GetEffects());
                float sum = 0.0f;
                CGameEffect** first = effects.RawFirst();
                unsigned count = first == 0 ? 0 : unsigned(effects.RawLast() - first);
                unsigned i = 0;
                _ReadWriteBarrier();
                if (i < count) {
                    do {
                        unsigned available = first ? unsigned(effects.RawLast() - first) : 0;
                        CGameEffect* const& otherRef = i < available ? first[i] : ECBase::ECDynArray<CGameEffect*>::s_default;
                        CGameEffect* other = otherRef;
                        if (other && other->effectType == 0x3f8 && other->id != effect->id) {
                            sum = other->GetFloat(0) + sum;
                            first = effects.RawFirst();
                        }
                        ++i;
                    } while (i < count);
                }
                holder->SEffectsHolder_SetAbilityUpkeepCost(sum);
            }
        }
    }
    return 1;
}
