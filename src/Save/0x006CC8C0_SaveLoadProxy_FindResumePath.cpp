// Looks for a readable client resume path, then falls back to the first available save.
#include <windows.h>
#include <xstring>
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include <string>
#include <sstream>
#include <memory>
#include <vector>
// Declare the standard string assignment used by this caller.
#define replace operator=(const basic_string&); basic_string& replace
#include "ECBase/ECString.h"
#undef replace
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class SaveFileInfo;
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    struct Bounds {
        T* first;
        T* last;
    };

    int unk0;
    Bounds storage;
    static T s_default;

    __forceinline unsigned GetCount(const Bounds& range) const {
        return range.first == 0 ? 0 : static_cast<unsigned>(range.last - range.first);
    }

    __forceinline unsigned GetCount(T* begin) const {
        return begin == 0 ? 0 : static_cast<unsigned>(storage.last - begin);
    }

    __forceinline T& ElementAt(unsigned index, T* begin) {
        if (!(index < GetCount(begin)))
            _invalid_parameter_noinfo();
        return storage.first[index];
    }

    __forceinline T& At(unsigned index, T* begin) {
        if (begin && index < GetCount(begin))
            return ElementAt(index, begin);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class NoMemberLookup {};
template<class T> class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, template<class> class L = NoMemberLookup,
         class S = InternalStorage, class N = ObserverNotification> class Attribute {
public:
    int unk0[3];
    T value;
    T& Get();
};
template<> class Attribute<int> {
public:
    int unk0[3];
    int value;
    int Get();
};
}
typedef SmartData::Attribute<ECBase::ECString> StringAttribute;
typedef ECBase::ECDynArray<SaveFileInfo*> SaveList;
class SaveFileInfo {
public:
    int pad0[0x60 / 4];
    SmartData::Attribute<int> unk60, unk70;
};
struct CClientOptions {
    char pad0[0x1a0];
    StringAttribute field_0x1A0;
};
extern CClientOptions* g_ClientOptions;

class SaveGame {
public:
    static std::wstring FindSave(const std::wstring* character, int slot, int kind);
};

class SaveLoadProxy {
public:
    char pad0[0xe4];
    StringAttribute strE4;
    char pad10C[0x134 - 0xe4 - sizeof(StringAttribute)];
    SmartData::Attribute<SaveList, SmartData::IndexedPointerMemberLookup> list134;

    bool CanOpenForRead(void* path);
    bool FindResumePath(std::wstring* outPath);
};

#pragma inline_depth(0)
// FUNCTION: 0x006CC8C0
bool SaveLoadProxy::FindResumePath(std::wstring* outPath)
{
    bool found = false;
    if (g_ClientOptions) {
        *outPath = g_ClientOptions->field_0x1A0.Get();
        found = CanOpenForRead(outPath);
    }
    if (!found) {
        __pragma(inline_depth(255))
        SaveList& saves = list134.Get();
        if (saves.GetCount(saves.storage)) {
            int slot = saves.At(0, saves.storage.first)->unk60.Get();
            int kind = saves.At(0, saves.storage.first)->unk70.Get();
            __pragma(inline_depth(0))
            *outPath = SaveGame::FindSave(&strE4.Get(), slot, kind);
            return CanOpenForRead(outPath);
        }
    }
    return found;
}
