#include "SmartData/TokenManager.h"
#include "SmartData/TokenStringReplacer.h"
#include "ECBase/ECDynArray.h"

namespace SmartData {
class NullAttribute;
extern NullAttribute g_nullAttribute;
}

namespace std {
template<> vector<SmartData::IAttribute*>::vector(unsigned);
template<> void vector<SmartData::IAttribute*>::_Tidy() throw();
template<> vector<SmartData::TokenPath>::vector(unsigned);
template<> vector<SmartData::TokenPath>::~vector();
}

namespace ECBase {
template<> ECDynArray<SmartData::TokenPath>::ECDynArray(unsigned int);
template<> ECDynArray<SmartData::TokenPath>::~ECDynArray();
}

namespace SmartData {
__forceinline Messages::Observable* GetObservable(IAttribute* attribute) {
    // The verified IAttribute header still declares slot 0x48 with a void return.
    typedef Messages::Observable* (__thiscall *Accessor)(IAttribute*);
    return (*reinterpret_cast<Accessor**>(attribute))[0x48 / sizeof(Accessor)](attribute);
}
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