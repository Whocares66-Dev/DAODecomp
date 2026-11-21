// Candidate for 0x0084D1A0 FacialAnimation::FacialAnimationManager::UnloadBlueprint.

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    int size;
    int unk18;
    wstring();
    ~wstring();
    bool FUN_004C0F10(const wstring* suffix, int len);
};
}

extern int DAT_00c39f04;

#include <Multithreading/ScopedLock.h>

namespace ECBase {
class ECString {
public:
    std::wstring Left(int n);
};
}

class String {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

class StringMap {
public:
    int pad[0x48 / 4];
    int* FindOrDefault(std::wstring* key);
};

namespace OC3Ent {
namespace Face {
class FxActor {
public:
    static bool __cdecl RemoveActor(FxActor* actor);
};
}
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    int pad0[0x60 / 4];
    StringMap unk60;
    int mutexA8;
    static std::wstring s_fxaExtension;
    void EraseBlueprint(std::wstring* name);
    bool UnloadBlueprint(std::wstring* name);
};
}

static __forceinline String* AsScript(const std::wstring& s)
{
    return (String*)&s;
}

// FUNCTION: 0x0084D1A0
bool FacialAnimation::FacialAnimationManager::UnloadBlueprint(std::wstring* name)
{
    Multithreading::ScopedLock lock(&this->mutexA8, false);
    lock.Lock(-1);
    std::wstring key;
    if (name->FUN_004C0F10(&s_fxaExtension, DAT_00c39f04)) {
        int n = name->size - DAT_00c39f04;
        AsScript(((ECBase::ECString*)name)->Left(n))->ToLowerAscii(&key);
    } else {
        ((String*)name)->ToLowerAscii(&key);
    }
    int* p = unk60.FindOrDefault(&key);
    if (*p == 0) return false;
    OC3Ent::Face::FxActor* id = ((OC3Ent::Face::FxActor**)*p)[1];
    ((FacialAnimationManager*)&unk60)->EraseBlueprint(&key);
    bool result = OC3Ent::Face::FxActor::RemoveActor(id);
    if (result == false) return false;
    return true;
}

