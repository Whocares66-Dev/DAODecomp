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

class ScriptBackend {
public:
    void ForScript_StringLowerCase(std::wstring* out);
};

namespace ECResMan {
struct RimEntry;
}

namespace stdext {
struct RimPair {
    int first;
    int second;
    char found;
};
template<class K, class V> class hash_map {
public:
    void find_pair(RimPair* out, std::wstring* key);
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
    bool IsRimRegistered(void* name);
private:
    int pad0[0x24];
    stdext::hash_map<std::wstring, ECResMan::RimEntry> rimMap;
    int pad1[(0xe8 - 0x90 - sizeof(stdext::hash_map<std::wstring, ECResMan::RimEntry>)) / 4];
    Multithreading::Mutex rimMutex;
};
}

// FUNCTION: 0x004C6270
bool ECResMan::ResMan::IsRimRegistered(void* name) {
    bool found = false;
    stdext::RimPair pair;
    std::wstring lower;
    ScriptBackend* sb = (ScriptBackend*)name;
    sb->ForScript_StringLowerCase(&lower);
    if (rimMutex.Lock(-1) == true) {
        rimMap.find_pair(&pair, &lower);
        if (pair.found == 1)
            found = true;
        rimMutex.Unlock();
    }
    return found;
}
