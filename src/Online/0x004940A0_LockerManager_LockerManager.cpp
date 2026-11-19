// Candidate for 0x004940A0 LockerManager::LockerManager.

void* operator_new(unsigned int size);

class OnlineDownload {
public:
    char pad0[0x40];
    OnlineDownload();
    void FUN_004244C0();
};

namespace Multithreading {
class Mutex {
public:
    char pad0[0x20];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
}

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace std {
struct OnlineRec48 { int a, b, c, d; };
struct OnlineRec68 { int a[17]; };
template<class T> class vector {
public:
    int unk0, unk4, unk8, unkC;
    vector(unsigned int count);
    void _Tidy();
    ~vector() { _Tidy(); }
};
template<> class vector<void*> {
public:
    int unk0, unk4, unk8, unkC;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class LockerManager {
public:
    int unk0;
    std::wstring wname4;
    int unk20;
    char pad24[0x28f8 - 0x24];
    int unk28f8;
    int unk28fc;
    int unk2900;
    std::vector<std::OnlineRec68> list2904;
    std::vector<std::OnlineRec48> list2914;
    OnlineDownload* download2924;
    OnlineDownload* download2928;
    int unk292c;
    int unk2930;
    int unk2934, unk2938, unk293c, unk2940, unk2944, unk2948, unk294c, unk2950;
    int unk2954, unk2958, unk295c, unk2960;
    Multithreading::Mutex mutex2964;
    Multithreading::Mutex mutex2984;
    std::vector<void*> list29a4;
    bool flag29b4;
    bool flag29b5;

    LockerManager();
};

LockerManager* g_lockerManager;

// FUNCTION: 0x004940A0
LockerManager::LockerManager()
    : list2904(0), list2914(0), unk2934(-1), unk2938(-1), unk293c(-1), unk2940(-1),
      unk2944(-1), unk2948(0x15e), unk294c(-1), unk2950(10), unk2954(-1), unk2958(10),
      unk295c(-1), unk2960(100), mutex2964(true, 0), mutex2984(true, 0), list29a4(0)
{
    download2924 = new OnlineDownload();
    download2928 = new OnlineDownload();
    unk20 = 0;
    unk28f8 = 0;
    unk28fc = 0;
    unk2900 = 2;
    g_lockerManager = this;
    unk292c = 0;
    unk2930 = 0;
    unk0 = 0;
    flag29b4 = false;
    flag29b5 = false;
}
