namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    wchar_t buf[8];
    int pad[3];
};
}

class String {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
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
    int pad0[3];
    int size;
};
}

namespace stdext {
struct RimNode {
    RimNode* next;
    RimNode* prev;
    int key[7];
    ECResMan::RimEntry second;
};
struct RimList {
    int pad0;
    RimNode* _Myhead;
};
struct RimIterator {
    RimList* _Mycont;
    RimNode* _Ptr;
    ECResMan::RimEntry& operator*() const {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Ptr != _Mycont->_Myhead)) _invalid_parameter_noinfo();
        return _Ptr->second;
    }
    ECResMan::RimEntry* operator->() const { return &**this; }
};
struct RimPair {
    RimIterator first;
    bool second;
};
template<class K, class V> class hash_map {
public:
    RimPair find_pair(const K& key);
private:
    int pad[10];
};
}

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
private:
    int pad[8];
};
}

namespace ECResMan {
class ResMan {
public:
    int GetRimSize(void* name, bool zeroIfMissing);
private:
    int pad0[0x24];
    stdext::hash_map<std::wstring, ECResMan::RimEntry> rimMap;
    int pad1[(0xe8 - 0x90 - sizeof(stdext::hash_map<std::wstring, ECResMan::RimEntry>)) / 4];
    Multithreading::Mutex rimMutex;
};
}

// FUNCTION: 0x004C6090
int ECResMan::ResMan::GetRimSize(void* name, bool zeroIfMissing) {
    int result = zeroIfMissing ? 0 : -1;
    std::wstring lower;
    String* s = (String*)name;
    s->ToLowerAscii(&lower);
    if (rimMutex.Lock(-1) == true) {
        stdext::RimPair pair = rimMap.find_pair(lower);
        if (pair.second == true)
            result = pair.first->size;
        rimMutex.Unlock();
    }
    return result;
}
