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
        bool ReleaseRim(void* name);
    };
    static ResMan* Manager();
};

// FUNCTION: 0x00706D90
void __cdecl RimRefCount_Release(void* name)
{
    int* p = g_rimRefCounts[name];
    if (0 < *p) {
        p = g_rimRefCounts[name];
        *p = *p - 1;
        p = g_rimRefCounts[name];
        if (*p == 0) {
            ECResMan::Manager()->ReleaseRim(name);
        }
    }
}
