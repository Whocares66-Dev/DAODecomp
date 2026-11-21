// Candidate for 0x0079EB00 VfxManager::DispatchAnimationEvents

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) { if (!(i < Size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T* At(unsigned int i, T* def) { if (i < Size()) return &(*this)[i]; return def; }
};
}
namespace ECBase {
struct unk_ptr { void* p; };
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
};
template<> class ECDynArray<unk_ptr> : public std::vector<void*> {
public:
    __forceinline ECDynArray(unsigned int count) : std::vector<void*>(count) {}
    void DeleteAll(char freeStorage);
};
}

namespace SmartData {
class Attribute {
public:
    int pad0[3];
    int unkC;
    __declspec(noinline) int Get() { return unkC; }
};
}

class CCVisualEffect {
public:
    char pad0[4];
    SmartData::Attribute attr4;
    char pad1[0x2c5 - 0x14];
    unsigned char field2C5;
};

namespace Animation {
class AnimationManager {
public:
    virtual void* v00(); virtual void* v04(); virtual void* v08(); virtual void* v0C();
    virtual void* v10(); virtual void* v14(); virtual void* v18(); virtual void* v1C();
    virtual void* v20(); virtual void* v24(); virtual void* v28(); virtual void* v2C();
    virtual void* v30(); virtual void* v34(); virtual void* v38();
    virtual void PlayEvents(int owner, ECBase::ECDynArray<ECBase::unk_ptr>& out, bool which);
    static AnimationManager* Get();
};
}

extern void* DAT_00c35348;

class VfxManager {
public:
    char pad0[0x44];
    ECBase::ECDynArray<CCVisualEffect*> effects;
    void DispatchAnimationEvents();
    bool HandleAnimationEvent(void* event);
};

// FUNCTION: 0x0079EB00
void VfxManager::DispatchAnimationEvents()
{
    struct Locals {
        ECBase::ECDynArray<ECBase::unk_ptr> ev;
        __forceinline Locals() : ev(0) {}
    } loc;
    ECBase::ECDynArray<ECBase::unk_ptr>& events = loc.ev;
    {
        unsigned int n = effects.Size();
        if (n != 0) {
            do {
                --n;
                CCVisualEffect* effect = *effects.At(n, &ECBase::ECDynArray<CCVisualEffect*>::s_default);
                if (effect->field2C5 == 1) {
                    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
                    mgr->PlayEvents(effect->attr4.Get(), events, true);
                    unsigned int count = events.Size();
                    unsigned int j = 0;
                    if (count > 0) {
                        do {
                            HandleAnimationEvent(*events.At(j, (void**)&DAT_00c35348));
                            j++;
                        } while (j < count);
                    }
                    events.DeleteAll(0);
                }
            } while (n > 0);
        }
    }
}
