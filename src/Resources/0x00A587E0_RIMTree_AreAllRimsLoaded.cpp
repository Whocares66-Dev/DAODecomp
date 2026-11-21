extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring {
    ~wstring();
    char pad[0x1c];
};
}

namespace ECBase {
struct ECString;
template<class T> struct ECDynArray {
    static std::wstring s_default;
};
}

namespace ECResMan {
struct ResMan {
    int GetRimLoadState(const std::wstring& name);
};
ResMan* __cdecl Manager();
}

struct WStrVec {
    std::wstring* first;
    std::wstring* last;
    __forceinline unsigned size() const {
        if (!first) return 0;
        return (unsigned)(last - first);
    }
    __forceinline const std::wstring& checkedAt(unsigned i) const {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline const std::wstring& at(unsigned i) const {
        if (i < size()) return checkedAt(i);
        return ECBase::ECDynArray<ECBase::ECString>::s_default;
    }
};

class RIMTree {
public:
    char pad0[0x4C];
    WStrVec rimNames;   // +0x4C
    static std::wstring MakeRimFileName(const std::wstring& name);
    bool AreAllRimsLoaded();
};

// FUNCTION: 0x00A587E0
bool RIMTree::AreAllRimsLoaded() {
    bool result = true;
    unsigned count = rimNames.size();
    for (unsigned i = 0; i < count; ++i) {
        std::wstring out = MakeRimFileName(rimNames.at(i));
        if (ECResMan::Manager()->GetRimLoadState(out) != 2) {
            result = false;
            break;
        }
    }
    return result;
}
