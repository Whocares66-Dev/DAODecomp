#include "DeleteHeroMessage.h"  // verified class header (tools/adopt.py)
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <windows.h>
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline int size() const { return first == 0 ? 0 : (int)(last-first); }
    __forceinline T& ElementAt(unsigned i) {
        if (!(i < (unsigned)size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& at(unsigned i) {
        if (!first || i >= (unsigned)size()) return s_default;
        return ElementAt(i);
    }
};
}
namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const ECBase::ECString& Find(const std::wstring&);
};
void DeleteTree(const std::wstring&, int,int,int,int);
}
struct HeroInfo { int pad0[0x98/4]; ECBase::ECString name98; };
namespace SmartData {
template<class T> class IndexedPointerMemberLookup {};
template<class T> class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T,template<class> class L,class S,class N> class Attribute {
public:
    T* Get();
};
}
class SaveLoadProxy {
public:
    int pad0[0x150/4];
    SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> list150;
    bool HandleMessage_DeleteHeroMessage(const DeleteHeroMessage&);
    void RefreshHeroes(bool);
};
__forceinline const wchar_t* WideText(const ECBase::ECString& text) {
    return text.c_str();
}
// Keep the standard-allocator string lifetime calls out of line while c_str() inlines.
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string();
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
#pragma strict_gs_check(on)
// FUNCTION: 0x006D0900
bool SaveLoadProxy::HandleMessage_DeleteHeroMessage(const DeleteHeroMessage& message)
{
    ECBase::ECDynArray<HeroInfo*>* list = list150.Get();
    if (message.field_0x4 < list->size()) {
        const ECBase::ECString& name = list->at(message.field_0x4)->name98;
        std::wstring path;
        ECBase::ECString::Format(&path,(unsigned short*)L"%ls%ls",WideText(ECFileAccess::Aliases::Get()->Find(L"PLAYERS")),WideText(name));
        ECFileAccess::DeleteTree(path,1,1,1,1);
        RefreshHeroes(false);
    }
    return true;
}
