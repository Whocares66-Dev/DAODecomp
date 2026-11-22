
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <Multithreading/ScopedLock.h>

struct CStr;

namespace std { struct wstring; }
class String { public: std::wstring* ToLowerAscii(std::wstring* out); };
namespace std {
struct string {
    int allocator;
    union { char buf[16]; char* ptr; } storage;
    unsigned size, capacity;
    ~string() { if (capacity >= 16) operator delete(storage.ptr); capacity = 15; size = 0; storage.buf[0] = 0; }
    const char* c_str() const { return capacity >= 16 ? storage.ptr : storage.buf; }
};
struct wstring : String {
    int allocator;
    union { wchar_t buf[8]; wchar_t* ptr; } storage;
    unsigned length, capacity;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    string FUN_004C3AE0();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool FUN_004C0F10(const ECString& suffix, unsigned count) const;
    ECString Left(unsigned count);
};
}



class Stub {
public:
    void* GetAddress_0xC();
};

template<class T> struct StringMap {
    int pad[0x58 / 4];
    T* FindOrDefault(const std::wstring& key);
};

namespace OC3Ent {
namespace Face {
class FxName {
public:
    struct Entry;
    Entry** id;
    FxName(const char* s);
    ~FxName();
    static Entry** NullName;
};
}
}

namespace OC3Ent { namespace Face {
struct FxAnim {
    int unk0;
    FxName name;
    int pad8[4];
    float start;
    float end;
    __forceinline float GetDuration() const { return end - start; }
    __forceinline float GetEndTime() const { return end; }
    int pad20[13];
};
struct FxAnimGroup {
    int unk0, unk4;
    FxAnim* entries;
    unsigned capacity, count;
    __forceinline unsigned FindAnim(const FxName& fx) {
        unsigned num = count;
        for (unsigned i = 0; i < num; ++i) {
            FxAnim* e = &entries[i];
            bool match;
            if (e->name.id != 0) {
                match = *e->name.id == *fx.id;
            } else {
                FxName::Entry** n = FxName::NullName;
                e->name.id = n;
                match = *e->name.id == *fx.id;
            }
            if (match) return i;
        }
        return (unsigned)-1;
    }
};
class FxAnimSet { public: FxAnimGroup* GetAnimGroup(); };
}}
namespace FacialAnimation {
class FacialAnimationManager {
public:
    char pad0[8];
    StringMap<OC3Ent::Face::FxAnimSet*> unk8;
    char pad60[0xa8 - 0x60];
    int mutexA8;
    bool LoadAnimSetInternal(ECBase::ECString* name);
    bool UnloadAnimSetInternal(ECBase::ECString* name);
    float GetAnimDuration(ECBase::ECString* name);
    static ECBase::ECString s_fxeExtension;
};
}

// FUNCTION: 0x0084E3F0
float FacialAnimation::FacialAnimationManager::GetAnimDuration(ECBase::ECString* name)
{
    FacialAnimationManager* self = this;
    float result = -1.0f;
    ECBase::ECString* nm = name;
    Multithreading::ScopedLock lock(&self->mutexA8, false);
    lock.Lock(-1);
    std::wstring key;
    if (name->FUN_004C0F10(s_fxeExtension, s_fxeExtension.length)) {
        unsigned length = name->length - s_fxeExtension.length;
        name->Left(length).ToLowerAscii(&key);
    } else {
        name->ToLowerAscii(&key);
    }
    OC3Ent::Face::FxAnimSet** slot = unk8.FindOrDefault(key);
    OC3Ent::Face::FxAnimSet* set = *slot;
    bool loaded = false;
    if (set == 0) {
        loaded = true;
        LoadAnimSetInternal(name);
        slot = unk8.FindOrDefault(key);
        set = *slot;
        if (set == 0) {
            return -1.0f;
        }
    }
    OC3Ent::Face::FxName fx(key.FUN_004C3AE0().c_str());
    OC3Ent::Face::FxAnimGroup* a = set->GetAnimGroup();
    unsigned found = a->FindAnim(fx);
    if (found != -1) {
        OC3Ent::Face::FxAnimGroup* b = set->GetAnimGroup();
        result = b->entries[found].GetDuration();
        b = set->GetAnimGroup();
        float temp = b->entries[found].end;
        if (result > temp) {
            float duration = set->GetAnimGroup()->entries[found].GetDuration();
            _ReadWriteBarrier();
            result = duration;
        } else {
            result = set->GetAnimGroup()->entries[found].end;
        }
    }
    if (loaded) {
        UnloadAnimSetInternal(name);
    }
    return result;
}



