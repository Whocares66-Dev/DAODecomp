#include "ECBase/ECString.h"
void __cdecl _invalid_parameter_noinfo();

namespace stdext {
template<class K, class V>
class hash_map {
public:
    void find_pair(void* out, const K* key);
    int pad[10];
};
}

#include "Multithreading/Mutex.h"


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
    stdext::hash_map<ECBase::ECString, RimEntry> rimMap;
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
    ECBase::ECString lower;
    ((ECBase::ECString*)name)->ToLowerAscii(lower);
    ECBase::ECString result;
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
            ECBase::ECString* lhs = (ECBase::ECString*)(*(char**)((char*)node + 0x24) + 4);
            result = *lhs + *(ECBase::ECString*)name;
        } else if (!IsGpuRimName(name)) {
            ECBase::ECString gpu(*(ECBase::ECString*)name);
            GpuRimName(&gpu);
            if (gpu.size() != 0) {
                rimMutex.Unlock();
                return ReleaseRim(&gpu);
            }
        }
        rimMutex.Unlock();
    }
    if (result.size() != 0) {
        flag = ReleaseSource(&result);
    }
    return flag;
}


