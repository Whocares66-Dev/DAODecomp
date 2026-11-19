namespace std {
struct _Tree_iterator {
    int pad[2];
};
template<class A, class B>
struct pair {
    pair();
    A first;
    B second;
};
class wstring {
public:
    wstring();
    ~wstring();
    void operator=(const wstring& other);
    wstring operator+(const wstring& right) const;
private:
    char pad[28];
};
}

class ScriptBackend {
public:
    std::wstring* ForScript_StringLowerCase(std::wstring* out);
};

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace ECBase {
class ECList {
public:
    void* GetNext_0xC(int* it);
    void* ListFrontOrDefault(int* it);
private:
    int pad[4];
};
}

class FileEntry {
public:
    virtual void v0();
    virtual void v1();
    virtual int Matches(std::wstring* name);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int Ready();
    std::wstring name;
    int pad1[(0x68 - 4 - sizeof(std::wstring)) / 4];
    bool flag68;
    bool flag69;
};

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    bool ResolveFilePath(std::wstring* inOutName);
private:
    int pad0;
    ECBase::ECList list;
    int pad1[0x12];
};
}

// FUNCTION: 0x004C5950
bool ECResMan::ResMan::ResolveFilePath(std::wstring* inOutName) {
    std::pair<std::_Tree_iterator, bool> pr;
    std::wstring lower;
    ((ScriptBackend*)inOutName)->ForScript_StringLowerCase(&lower);
    if (Lock(0) == 1) {
        FileEntry* e = *(FileEntry**)list.ListFrontOrDefault((int*)&pr);
        while (pr.second) {
            if (e->flag69 && !e->flag68 &&
                (e->Ready() == 0 || e->Ready() == 1) &&
                e->Matches(&lower)) {
                *inOutName = e->name + *inOutName;
                Unlock();
                return true;
            }
            e = *(FileEntry**)list.GetNext_0xC((int*)&pr);
        }
        Unlock();
    }
    return false;
}
