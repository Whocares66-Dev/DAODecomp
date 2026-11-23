#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include <hash_map>

class Resource;
class String : public ECBase::ECString {
public:
    ECBase::ECString* ToLowerAscii(ECBase::ECString*);
};

namespace ECResMan {
class NameList;
class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(Resource*, unsigned int, unsigned int, bool) = 0;
    virtual void* Find(void*);
    virtual bool Empty(bool, bool) = 0;
    virtual bool Add(void*, unsigned int) = 0;
    virtual bool ListNames(NameList*, String*, unsigned char, unsigned int);
    virtual bool Decrypt(void*, unsigned int);
    virtual void Close();
    virtual int GetSortRank() = 0;

    ECBase::ECString GetFileName();
    bool Lock(bool);
    bool Unlock();

    ECBase::ECString name; // +0x04
    int pad20[(0x60 - 0x20) / 4];
    unsigned int priority; // +0x60
};
}

extern int g_invalidCount;
extern int g_invalidA;
extern int g_invalidB;
__declspec(noinline) void __cdecl _invalid_parameter_noinfo() {
    int a = g_invalidA;
    int b = g_invalidB;
    int c = g_invalidCount;
    g_invalidCount = a * b + c * a + b / c;
}

namespace ECResMan { struct RimEntry { int unk; }; }

namespace stdext {
struct FindPairResult {
    void* first;
    void* second;
    bool found;
};
template<> class hash_map<ECBase::ECString, ECResMan::RimEntry> {
public:
    void find_pair(FindPairResult* out, const ECBase::ECString* key);
private:
    int pad[0xa];
};
}

namespace ECResMan {
class ErfSource {
public:
    bool OpenFile();
    unsigned int LoadDirectory();
};
class RIMSource {
public:
    void SetManagerState(int status);
    bool StartLoad(bool noPendingUser, void* continuationTask, void* continuationStatus);
    void Pump();
};

class ResMan {
public:
    bool FinishRimLoad(void* source, int a, int b);
    void AddSource(void* ptr, unsigned kind, int priority, int x, void** pp, int y, int z);
private:
    int pad0[0x17];
    Multithreading::Mutex mutex;
    int mapStorage[4];
    int pad1[1];
    stdext::hash_map<ECBase::ECString, RimEntry> rimMap;
    int pad2[(0xe8 - 0x90 - 0x28) / 4];
    Multithreading::Mutex rimMutex;
};
}

// FUNCTION: 0x004C8190
bool ECResMan::ResMan::FinishRimLoad(void* source, int a, int b) {
    volatile bool ok = false;
    ResourceSource* src = (ResourceSource*)source;
    if (src->Lock(false)) {
        if (!((ErfSource*)source)->OpenFile()) return false;
        {
            if (((ErfSource*)source)->LoadDirectory() > 0) {
                ((RIMSource*)source)->SetManagerState(1);
                if (((RIMSource*)source)->StartLoad(false, (void*)a, (void*)b)) {
                    ((RIMSource*)source)->Pump();
                    ok = true;
                }
            }
            src->Unlock();
            if (*(bool*)&ok) {
                typedef unsigned char (__thiscall *KindFn)(void*);
                int prio = src->priority;
                void* local = source;
                void* ptr = &src->name;
                AddSource(ptr, src->GetSortRank(),
                          prio, 0, &local, 0, 0);
                ECBase::ECString lower;
                {
                    ((String&)src->GetFileName()).ToLowerAscii(&lower);
                }
                rimMutex.Lock(-1);
                stdext::FindPairResult res;
                rimMap.find_pair(&res, &lower);
                if (res.found == 1) {
                    void* first = res.first;
                    void* second = res.second;
                    if (first == 0) _invalid_parameter_noinfo();
                    if (second == *(void**)((char*)first + 4)) _invalid_parameter_noinfo();
                    *((char*)second + 0x34) = 1;
                }
                rimMutex.Unlock();
            }
        }
    }
    return ok;
}




