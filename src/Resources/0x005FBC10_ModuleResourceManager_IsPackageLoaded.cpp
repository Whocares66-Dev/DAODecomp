namespace std {
struct wstring {
    char pad[28];
    ~wstring();
};
}

namespace ECBase {
struct ECString : std::wstring {
    bool operator==(const ECString& other);
};
template<class T>
struct ECDynArray {
    int unk0;
    T* volatile first;
    T* volatile last;
    static T s_default;
    __forceinline unsigned size() const { T* f=first; if (!f) return 0; return last-f; }
    __forceinline T& operator[](unsigned i) { if (i<size()) return first[i]; return s_default; }
};
}

struct String {
    ECBase::ECString ToLowerAscii();
};

class ModuleResourceManager {
public:
    char pad0[0x84];
    ECBase::ECDynArray<ECBase::ECString> packageNames;
    bool IsPackageLoaded(void* name);
};

// FUNCTION: 0x005FBC10
bool ModuleResourceManager::IsPackageLoaded(void* name)
{
    ECBase::ECString lower = ((String*)name)->ToLowerAscii();
    for (unsigned idx=0; idx<packageNames.size(); ++idx) {
        if (lower == ((String*)&packageNames[idx])->ToLowerAscii()) return true;
    }
    return false;
}
