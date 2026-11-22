// Isolate legacy dependency declarations supplied by the consolidated headers.
#define vector NativeVector
#include "ECBase/ECString.h"
#undef vector
#define wstring FrameBufferEffectsWideString
#define ECString FrameBufferEffectName
#define Core FrameBufferResourceCore
#define push_back __declspec(noalias) push_back
#include "Renderer/FrameBufferEffects.h"
#undef push_back
#undef Core
#undef ECString
#undef wstring
#define wstring FBEffectRequestWideString
#include "Renderer/FBEffectRequest.h"
#undef wstring

class Core {
public:
    template<class T> __declspec(noalias) int VectorIndexOf(const T& value);
};
namespace std { template<class T> T vector<T>::s_default; }

template<class T>
__forceinline void AddUnique(std::vector<T>* entries, const T& value)
{
    if (reinterpret_cast<Core*>(entries)->VectorIndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer {
FrameBufferEffect* __cdecl FindFrameBufferEffect(ECBase::ECString* name);
}

namespace Renderer {
// FUNCTION: 0x00457430
void __cdecl MergeLoadedFBEffects(FBEffectRequest* request, std::vector<FrameBufferEffect*>* effects)
{
    unsigned i = 0;
    struct {
        unsigned char pad0, pad1, pad2;
        bool handled;
        unsigned count;
        unsigned dependency;
    } loop;

    loop.handled = request->owner == 0;
    loop.count = effects->size();
    _ReadWriteBarrier();
    while (i < loop.count) {
        FrameBufferEffect* effect = reinterpret_cast<ECBase::ECDynArray<FrameBufferEffect*>*>(effects)->At(i);
        FrameBufferEffect* loaded = FindFrameBufferEffect(reinterpret_cast<ECBase::ECString*>(&effect->name));
        if (loaded) {
            if (loaded != effect) {
                delete effect;
                reinterpret_cast<ECBase::ECDynArray<FrameBufferEffect*>*>(effects)->At(i) = loaded;
                effect = loaded;
            }
        } else {
            g_loadedFrameBufferEffects.Add(effect, 0);
        }

        if (!loop.handled && reinterpret_cast<ECBase::ECString&>(request->effect).EqualsNoCase(reinterpret_cast<ECBase::ECString*>(&effect->name))) {
            loop.handled = true;
            FrameBufferEffect* owner = reinterpret_cast<FrameBufferEffect*>(request->owner);
            loop.dependency = reinterpret_cast<unsigned>(effect);
            AddUnique(reinterpret_cast<std::vector<unsigned>*>(reinterpret_cast<char*>(owner) + 0x70), loop.dependency);
            loop.dependency = static_cast<unsigned>(request->owner);
            AddUnique(reinterpret_cast<std::vector<unsigned>*>(reinterpret_cast<char*>(effect) + 0x60), loop.dependency);
        }
        ++i;
    }

    if (loop.count == 0)
        return;
    g_loadedFrameBufferEffects.Sort();
}
}
