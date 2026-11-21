#include <windows.h>

extern int g_invalidCount;
extern int g_invalidA;
extern int g_invalidB;
__declspec(noinline) void __cdecl _invalid_parameter_noinfo() {
    int a = g_invalidA;
    int b = g_invalidB;
    int c = g_invalidCount;
    g_invalidCount = a * b + c * a + b / c;
}

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[3];
    wchar_t buf[8];
};
}

class String {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
private:
    int pad[8];
};
}

namespace stdext {
struct FindPairResult {
    void* first;
    void* second;
    bool found;
};
template<class K, class V> class hash_map {
public:
    void find_pair(FindPairResult* out, const K* key);
private:
    int pad[0xa];
};
}

namespace ECResMan {
struct RimEntry { int unk; };

class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void*, unsigned, unsigned, bool) = 0;
    virtual void* Find(void*);
    virtual bool Empty(bool, bool) = 0;
    virtual bool Add(void*, unsigned) = 0;
    virtual bool ListNames(void*, void*, unsigned char, unsigned);
    virtual bool Decrypt(void*, unsigned);
    virtual void Close();
    virtual unsigned GetSortRank() = 0;
    std::wstring name; char pad20[0x40]; int priority;
    bool Lock(bool block);
    bool Unlock();
    std::wstring GetFileName();
};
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
    stdext::hash_map<std::wstring, RimEntry> rimMap;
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
                std::wstring lower;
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




