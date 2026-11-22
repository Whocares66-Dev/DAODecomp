extern "C" void __cdecl _invalid_parameter_noinfo();
#include <windows.h>
namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; } bx;
    unsigned size, res;
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    __forceinline const wchar_t* c_str() const { return res >= 8 ? bx.ptr : bx.buf; }
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString() : std::wstring() {}
    ECString(const wchar_t* p) : std::wstring(p) {}
    static void __cdecl Format(void*, unsigned short*, ...);
};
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
    const ECBase::ECString& Find(const ECBase::ECString&);
};
void DeleteTree(const ECBase::ECString&, int,int,int,int);
}
struct HeroInfo { int pad0[0x98/4]; ECBase::ECString name98; };
struct DeleteHeroMessage { int unk0; int index; };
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
// FUNCTION: 0x006D0900
bool SaveLoadProxy::HandleMessage_DeleteHeroMessage(const DeleteHeroMessage& message)
{
    ECBase::ECDynArray<HeroInfo*>* list = list150.Get();
    if (message.index < list->size()) {
        const ECBase::ECString& name = list->at(message.index)->name98;
        ECBase::ECString path;
        ECBase::ECString::Format(&path,(unsigned short*)L"%ls%ls",ECFileAccess::Aliases::Get()->Find(L"PLAYERS").c_str(),name.c_str());
        ECFileAccess::DeleteTree(path,1,1,1,1);
        RefreshHeroes(false);
    }
    return true;
}
