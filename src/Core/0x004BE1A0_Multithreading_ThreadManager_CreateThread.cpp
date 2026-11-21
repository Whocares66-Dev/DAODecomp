namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
};
}

void* operator_new(unsigned int size);
void _invalid_parameter_noinfo();
extern void* DAT_00C2B594;

namespace std { template<class T> class vector { public: int unk0; T* first; T* last; T* end; __declspec(noalias) void push_back(const T&); __forceinline int size() { if (!first) return 0; return last-first; } }; }
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __declspec(noalias) void push_back(const T& v);
    T* Back();
};
}

class Unnamed_004BDE40 { public: char pad[0x30]; Unnamed_004BDE40(); };

namespace Multithreading {
class Thread {
public:
    char pad[0x58];
    Thread(unsigned int mask, const std::wstring& n, bool a, int b, bool suspended);
};

class ThreadManager {
public:
    char pad0[4];
    std::vector<void*> ThreadManager_data;   // +4
    ECBase::ECDynArray<void*> list14;               // +0x14
    unsigned int unk24;                             // +0x24 (indexed by kind)
    char pad1[0x50 - 0x28];
    std::vector<void*> list50;               // +0x50
    void* FUN_004BDE40();
    void* CreateThread(const char* name, int pooled, int kind, int unknown);
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x004BE1A0
void* Multithreading::ThreadManager::CreateThread(const char* name, int pooled, int kind, int unknown)
{
    bool zero = ThreadManager_data.size() == 0;
    name = (const char*)new Multithreading::Thread(
        ThreadManager_data.size(),
        (const wchar_t*)name, zero, unknown, true);
    ThreadManager_data.push_back((void* const&)name);
    if (!pooled) {
        name = (const char*)new Unnamed_004BDE40();
        list14.push_back((void* const&)name);
        void** value = list14.Back();
        list50.push_back(*value);
        void** puVar5 = (void**)list14.Back();
        (&unk24)[kind] = (unsigned int)*puVar5;
        return (void*)kind;
    }
    void** puVar5 = list14.first;
    if (puVar5 == 0 || (list14.last - puVar5) == 0) {
        puVar5 = &DAT_00C2B594;
    } else {
        if ((unsigned)(list14.last - puVar5) <= 0) _invalid_parameter_noinfo();
        puVar5 = list14.first;
    }
    list50.push_back(*puVar5);
    puVar5 = list14.first;
    if (puVar5 == 0 || (list14.last - puVar5) == 0) {
        puVar5 = &DAT_00C2B594;
    } else {
        if ((unsigned)(list14.last - puVar5) <= 0) _invalid_parameter_noinfo();
        puVar5 = list14.first;
    }
    (&unk24)[kind] = (unsigned int)*puVar5;
    return puVar5;
}
