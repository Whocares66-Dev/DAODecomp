namespace std {
struct wstring {
    char pad[0x1C];
    ~wstring();
};
}

namespace ECBase {
class ECString;
template<class T> class ECDynArray {
public:
    static std::wstring s_default;
};
}

namespace ECResMan {
class ResMan {
public:
    int GetRimLoadState(void* name);
    void AddSource(void* name, int a, int b, int c, int d, int e, int f);
    bool LoadRim(void* name, bool async, int a, int b, int offsetOverride, int c, int d);
};
ResMan* __cdecl Manager();
}

class RIMTreeManager {
public:
    void SendRimLoaded(void* rimName);
};

class RIMTree {
public:
    char pad0[0x4c];
    std::wstring* first;     // +0x4c
    std::wstring* last;      // +0x50
    char pad1[0x8];          // +0x54
    RIMTreeManager* manager; // +0x5C
    bool Load();
    const std::wstring& ElemName(unsigned i, int off);
    static std::wstring MakeRimFileName(const std::wstring& name);
    std::wstring GetRimPath(const std::wstring& name);
};

__forceinline const std::wstring& RIMTree::ElemName(unsigned i, int off) {
 unsigned n=first ? last-first : 0;
 if (i < n) return *(std::wstring*)((char*)*(std::wstring* volatile*)&first+off);
 return ECBase::ECDynArray<ECBase::ECString>::s_default;
}
// FUNCTION: 0x00A588F0
bool RIMTree::Load() {

    bool result = true;
    unsigned count;
    if (first == 0)
        count = 0;
    else
        count = (unsigned)(((int)((char*)last - (char*)first)) / 28);
    unsigned i = 0;
    if (count > 0) {
        do {
            std::wstring name = MakeRimFileName(ElemName(i, i * 28));
            int st = ECResMan::Manager()->GetRimLoadState(&name);
            if (st != 2 && st != 1) {
                std::wstring path = GetRimPath(ElemName(i, i * 28));
                ECResMan::Manager()->AddSource(&path, 1, 0x186a7, 0, 0, 0, 0);
                result = ECResMan::Manager()->LoadRim(&name, false, 0, 0, -1, -1, -1);
                if (!result)
                    break;
                manager->SendRimLoaded((void*)&ElemName(i, i * 28));
            }

        } while (++i < count);
    }
    return result;
}



