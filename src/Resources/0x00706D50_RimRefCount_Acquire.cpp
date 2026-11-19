// Candidate for 0x00706D50 RimRefCount::Acquire.

namespace std {
struct wstring;
template <class K, class V>
struct map {
    V* operator[](void* key);
};
}

extern std::map<std::wstring, int> g_rimRefCounts;

struct ECResMan {
    struct ResMan {
        void LoadRim(void* name, bool async, int a, int b, int offsetOverride, int c, int d);
    };
    static ResMan* Manager();
};

// FUNCTION: 0x00706D50
void __cdecl RimRefCount_Acquire(void* name)
{
    int* p = g_rimRefCounts[name];
    if (*p == 0) {
        ECResMan::Manager()->LoadRim(name, true, 0, 0, 0x50, -1, -1);
    }
    p = g_rimRefCounts[name];
    *p = *p + 1;
}
