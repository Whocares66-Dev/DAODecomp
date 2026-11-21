namespace std {
class wstring {
public:
    int pad[3];
    wchar_t buf[8];
    wstring();
    ~wstring();
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    struct FindResult {
        int* first;
        V* second;
        unsigned char found;
    };
    void find_pair(FindResult* out, K* key);
    int pad[10];
};
}

#include "Multithreading/Mutex.h"

class String {
public:
    void ToLowerAscii(std::wstring* out);
};

extern int g_invalidCount;
extern int g_invalidA;
extern int g_invalidB;
__declspec(noinline) void __cdecl _invalid_parameter_noinfo() {
    int a = g_invalidA;
    int b = g_invalidB;
    int c = g_invalidCount;
    g_invalidCount = a * b + c * a + b / c;
}

namespace ECResMan {
struct RimEntry {
    int pad0[0xb];
    int state;
    int pad1[1];
    unsigned char flag;
};

class ResMan {
public:
    int GetRimLoadState(void* name);
private:
    int pad0[0x90 / 4];
    stdext::hash_map<std::wstring, RimEntry> rimMap;
    int pad1[(0xe8 - 0x90 - 0x28) / 4];
    Multithreading::Mutex rimMutex;
};
}

// FUNCTION: 0x004C5FA0
int ECResMan::ResMan::GetRimLoadState(void* name) {
    int result = 0;
    int* node;
    std::wstring key;
    ((String*)name)->ToLowerAscii(&key);
    if (rimMutex.Lock(-1) == true) {
        stdext::hash_map<std::wstring, RimEntry>::FindResult r;
        rimMap.find_pair(&r, &key);
        if (r.found == 1) {
            result = (int)r.first;
            if (result == 0) {
                _invalid_parameter_noinfo();
            }
            RimEntry* entry = r.second;
            if ((int)entry == ((int*)result)[1]) {
                _invalid_parameter_noinfo();
            }
            result = entry->state;
            if (result == 2 && entry->flag == 0) {
                result = 1;
            }
        }
        rimMutex.Unlock();
    }
    return result;
}

