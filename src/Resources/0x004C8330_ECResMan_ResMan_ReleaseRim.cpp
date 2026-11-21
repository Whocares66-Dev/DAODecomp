void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad0[1];
    wchar_t buf[8];
    int size;
    int pad1[1];
    wstring();
    wstring(const wstring& o);
    ~wstring();
    wstring& operator=(const wstring& o);
    wstring operator+(const void* right) const;
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    void find_pair(void* out, const K* key);
    int pad[10];
};
}

#include "Multithreading/Mutex.h"

class String {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

namespace ECResMan {
struct RimEntry;
bool IsGpuRimName(void* name);
void GpuRimName(void* name);

class ResMan {
public:
    bool ReleaseRim(void* name);
    bool ReleaseSource(void* param_1);
private:
    int pad0[0x17];
    Multithreading::Mutex lockMutex;
    int mapStorage[4];
    int pad1[1];
    stdext::hash_map<std::wstring, RimEntry> rimMap;
    int pad2[12];
    Multithreading::Mutex rimMutex;
};
}

struct RimFindPair {
    void* first;
    void* second;
    bool ok;
};

// FUNCTION: 0x004C8330
bool ECResMan::ResMan::ReleaseRim(void* name) {
    bool flag = false;
    std::wstring lower;
    ((String*)name)->ToLowerAscii(&lower);
    std::wstring result;
    RimFindPair p;
    if (rimMutex.Lock(-1) == 1) {
        rimMap.find_pair(&p, &lower);
        if (p.ok == 1) {
            if (p.first == 0) {
                _invalid_parameter_noinfo();
            }
            void* node = p.second;
            if (node == ((void**)p.first)[1]) {
                _invalid_parameter_noinfo();
            }
            std::wstring* lhs = (std::wstring*)(*(char**)((char*)node + 0x24) + 4);
            result = *lhs + name;
        } else if (!IsGpuRimName(name)) {
            std::wstring gpu(*(std::wstring*)name);
            GpuRimName(&gpu);
            if (gpu.size != 0) {
                rimMutex.Unlock();
                return ReleaseRim(&gpu);
            }
        }
        rimMutex.Unlock();
    }
    if (result.size != 0) {
        flag = ReleaseSource(&result);
    }
    return flag;
}


