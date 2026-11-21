#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad0[7];
    wstring();
    wstring(const wstring&);
    ~wstring();
};
}

namespace Multithreading {


struct ScopedLock {
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

struct FindResult {
    int head;
    int node;
    bool found;
};

namespace stdext {
template<class K, class V> struct hash_map {
    int pad[4];
    void find_pair(FindResult* out, void* key);
};
}

void __cdecl _invalid_parameter_noinfo();

struct StringMap {
    int pad[3];
    StringMap(int pred);
    ~StringMap();
};

namespace Graphics {
struct MaterialParameterNames : StringMap {
    int pad1[15];
    static Multithreading::Mutex s_mutex;
    unsigned int FindId(void* name);
};
}

// FUNCTION: 0x005067A0
unsigned int Graphics::MaterialParameterNames::FindId(void* name)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    FindResult r;
    ((stdext::hash_map<std::wstring, int>*)this)->find_pair(&r, name);
    if (r.found) {
        int head = *(volatile int*)&r.head;
        if (head == 0) {
            _invalid_parameter_noinfo();
        }
        int node = *(volatile int*)&r.node;
        if (node == *(int*)(head + 4)) {
            _invalid_parameter_noinfo();
        }
        return *(unsigned int*)(node + 0x24);
    }
    return 0xffffffff;
}



