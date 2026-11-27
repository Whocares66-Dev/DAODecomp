#include "SmartData/TokenStringObserver.h"
#include "Messages/Observer.h"
#include "SmartData/TokenManager.h"
#include "SmartData/TokenStringReplacer.h"
#include "ECBase/ECDynArray.h"

extern unsigned char DAT_00bf9b51;

namespace SmartData {
class NullAttribute;
}


namespace SmartData {
extern NullAttribute g_nullAttribute;
}


namespace std {
template<> vector<SmartData::IAttribute*>::vector(unsigned);
}


namespace std {
template<> void vector<SmartData::IAttribute*>::_Tidy() throw();
}


namespace std {
template<> vector<SmartData::TokenPath>::vector(unsigned);
}


namespace std {
template<> vector<SmartData::TokenPath>::~vector();
}


namespace ECBase {
template<> ECDynArray<SmartData::TokenPath>::ECDynArray(unsigned int);
}


namespace ECBase {
template<> ECDynArray<SmartData::TokenPath>::~ECDynArray();
}


namespace SmartData {
__forceinline Messages::Observable* GetObservable(IAttribute* attribute) {
    // The verified IAttribute header still declares slot 0x48 with a void return.
    typedef Messages::Observable* (__thiscall *Accessor)(IAttribute*);
    return (*reinterpret_cast<Accessor**>(attribute))[0x48 / sizeof(Accessor)](attribute);
}
}


// FUNCTION: 0x005C7580
void SmartData::TokenStringObserver::OnNotifierDestroyed(void* attribute) {
    StopObservingAll();
    resolved = false;
    dirty = true;
    DAT_00bf9b51 = 1;
}

// FUNCTION: 0x005C7AC0
void SmartData::TokenStringObserver::Resolve(Messages::Observable* skipOwner) {
    if (s_updateEnabled) {
        StopObservingAll();
        ECBase::ECDynArray<IAttribute*> trail(0);
        if (singlePath) {
            finalAttribute = TokenManager::Get()->ResolvePath(TokenPath(text, '.'), &trail);
        } else {
            ECBase::ECDynArray<TokenPath> paths(0);
            TokenManager::Get()->ReplaceTokens(text, &paths);
            for (unsigned i = 0; i < paths.size(); ++i)
                TokenManager::Get()->ResolvePath(paths[i], &trail);
        }

        bool failed = false;
        for (unsigned i = 0; i < trail.size(); ++i) {
            if (!trail[i] || trail[i] == reinterpret_cast<IAttribute*>(&g_nullAttribute)) {
                failed = true;
                break;
            }
            Messages::Observable* owner = GetObservable(trail[i]);
            if (owner && owner != skipOwner)
                Observe(owner);
        }
        resolved = !failed;
        UpdateValue();
    }
}

// FUNCTION: 0x005C7CE0
void SmartData::TokenStringObserver::Refresh() {
    Resolve(0);
}

// FUNCTION: 0x005C7CF0
void SmartData::TokenStringObserver::Update(float dt)
{
    if (!s_updateEnabled || !dirty) {
        return;
    }
    float zero = 0.0f;
    if (delay > zero) {
        elapsed = elapsed + dt;
        if (!(delay <= elapsed)) {
            return;
        }
        elapsed = zero;
    }
    if (!resolved) {
        Resolve(0);
        dirty = false;
        return;
    }
    UpdateValue();
    dirty = false;
}
