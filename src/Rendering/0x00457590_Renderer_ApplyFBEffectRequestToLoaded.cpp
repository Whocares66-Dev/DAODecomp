#include <windows.h>
#include "ECBase/ECString.h"
// Keep the request header's original string layout isolated from the STL.
#define std FBRequestStd
#include <Renderer/FBEffectRequest.h>
#undef std
// The effects header contains legacy dependency declarations.
#define std FBEffectsStd
#define ECBase FBEffectsECBase
#define Core FBEffectsCore
#include "Renderer/FrameBufferEffects.h"
#undef Core
#undef ECBase
#undef std

class Core {
public:
    template<class T> __declspec(noalias) int VectorIndexOf(const T& value);
};

namespace FBEffectsStd {
template<class T> T vector<T>::s_default;
}

template<class T>
__forceinline T& AtOrDefault(FBEffectsStd::vector<T>& entries, unsigned index)
{
    if (index < entries.size())
        return entries[index];
    return FBEffectsStd::vector<T>::s_default;
}

template<class T>
__forceinline void AddUnique(FBEffectsStd::vector<T>* entries, const T& value)
{
    if (reinterpret_cast<Core*>(entries)->VectorIndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer {
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest* request);
}

// FUNCTION: 0x00457590
void __cdecl Renderer::ApplyFBEffectRequestToLoaded(FBEffectRequest* request)
{
    unsigned count;
    bool found;
    if (request->owner) {
        unsigned index = 0;
        count = g_loadedFrameBufferEffects.effects.size();
        found = false;
        do {
            if (index >= count)
                break;
            FrameBufferEffect* effect = AtOrDefault(g_loadedFrameBufferEffects.effects, index);
            if (reinterpret_cast<ECBase::ECString&>(request->effect).EqualsNoCase(reinterpret_cast<ECBase::ECString*>(&effect->name))) {
                found = true;
                AddUnique(reinterpret_cast<FBEffectsStd::vector<unsigned>*>(request->owner + 0x70), reinterpret_cast<unsigned>(effect));
                AddUnique(reinterpret_cast<FBEffectsStd::vector<unsigned>*>(reinterpret_cast<char*>(effect) + 0x60), static_cast<unsigned>(request->owner));
            }
            ++index;
        } while (!found);
    }
}
