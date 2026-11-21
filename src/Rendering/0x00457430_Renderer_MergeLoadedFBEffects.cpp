extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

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

struct FBEffectRequest {
    FrameBufferEffect* owner;
    ECBase::ECString file;
    ECBase::ECString effect;
};

FrameBufferEffect* __cdecl FindFrameBufferEffect(ECBase::ECString* name);

class FrameBufferEffects {
public:
    void Add(FrameBufferEffect* effect, unsigned char sort);
    void Sort();
};
}

extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects;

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
        FrameBufferEffect* effect = effects->atOrDefault(i);
        FrameBufferEffect* loaded = FindFrameBufferEffect(&effect->name);
        if (loaded) {
            if (loaded != effect) {
                delete effect;
                effects->atOrDefault(i) = loaded;
                effect = loaded;
            }
        } else {
            g_loadedFrameBufferEffects.Add(effect, 0);
        }

        if (!loop.handled && request->effect.EqualsNoCase(&effect->name)) {
            loop.handled = true;
            FrameBufferEffect* owner = request->owner;
            loop.dependency = reinterpret_cast<unsigned>(effect);
            AddUnique(&owner->requirements, loop.dependency);
            loop.dependency = reinterpret_cast<unsigned>(request->owner);
            AddUnique(&effect->dependents, loop.dependency);
        }
        ++i;
    }

    if (loop.count == 0)
        return;
    g_loadedFrameBufferEffects.Sort();
}
}
