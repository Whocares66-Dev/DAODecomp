#include <Renderer/FBEffectRequest.h>

void _invalid_parameter_noinfo();

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
private:
    int unk0[7];
};
}

class Core {
public:
    template<class T> __declspec(noalias) int VectorIndexOf(const T& value);
};

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* capacity;
    static T s_default;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }

    __forceinline T& operator[](unsigned index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }

    __forceinline T& atOrDefault(unsigned index) {
        if (index < size())
            return (*this)[index];
        return s_default;
    }

    __declspec(noalias) void push_back(const T& value);
};

template<class T> T vector<T>::s_default;
}

template<class T>
__forceinline void AddUnique(std::vector<T>* entries, const T& value)
{
    if (reinterpret_cast<Core*>(entries)->VectorIndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    virtual void Run();

    unsigned char enabled;
    ECBase::ECString name;
    int pad24[(0x60 - 0x24) / 4];
    std::vector<unsigned> dependents;
    std::vector<unsigned> requirements;
};

struct FrameBufferEffects {
    std::vector<FrameBufferEffect*> effects;
    bool enabled;
};
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest* request);
}

extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects;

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
            FrameBufferEffect* effect = g_loadedFrameBufferEffects.effects.atOrDefault(index);
            if (reinterpret_cast<ECBase::ECString&>(request->effect).EqualsNoCase(&effect->name)) {
                found = true;
                AddUnique(&reinterpret_cast<FrameBufferEffect*>(request->owner)->requirements, reinterpret_cast<unsigned>(effect));
                AddUnique(&effect->dependents, static_cast<unsigned>(request->owner));
            }
            ++index;
        } while (!found);
    }
}

