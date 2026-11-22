namespace std {
struct TreeIter {
    void* node;
    void* head;
};
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
template<class K, class V> struct map {
    pair<TreeIter, bool>* erase(void* out, void* key);
};
}

namespace ECBase {
template<class T> class ECList {
public:
    void** GetNext_0xC(void* it);
    std::pair<std::TreeIter, bool>* erase(void* out, void* key);
};
}

class Stub {
public:
    void** ListFrontOrDefault(void* out);
};

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace ECResMan {
class Source {
public:
    virtual void Destroy(int);
    virtual void vf4();
    virtual void vf8();
    virtual bool Probe(char a, char b);
    int pad[0xa];
    int unk2C;
    int pad2[(0x68 - 0x30) / 4];
    char unk68;
};

}
void _invalid_parameter_noinfo();

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    void UnindexSourceByType(Source* src);
    bool SweepClosedSources(char flag);
private:
    int unk0;
    int unk4[0x16];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C6490
bool ECResMan::ResMan::SweepClosedSources(char flag) {
    static unsigned s_sweepSlice;
    if (unk0 > 0) {
        return true;
    }
    if (unk0 < 0) {
        unk0 = 0;
    }
    bool result = true;
    if (Lock(1)) {
        char sweepAll;
        if (flag == 0 || (sweepAll = 0, s_sweepSlice == 0)) {
            sweepAll = 1;
        }
        s_sweepSlice = (s_sweepSlice + 1) % 5;
        std::pair<std::TreeIter, bool> it;
        Source* p = (Source*)*((Stub*)unk4)->ListFrontOrDefault(&it);
        bool valid = it.second;
        if (valid == 1) {
            do {
                if (!p->Probe(flag, sweepAll)) { result = false; break; }
                if (p->unk68 == 0 || p->unk2C != 0) {
                    p = (Source*)*((ECBase::ECList<Source*>*)unk4)->GetNext_0xC(&it);
                    valid = it.second;
                } else {
                    UnindexSourceByType(p);
                    p->Destroy(1);
                    struct { std::TreeIter first; bool second; } tmp;
                    std::pair<std::TreeIter, bool>* r = ((ECBase::ECList<Source*>*)unk4)->erase(&tmp, &it);
                    valid = r->second;
                    void* n = r->first.node;
                    void* h = r->first.head;
                    it.first.node = n;
                    it.first.head = h;
                    it.second = valid;
                    if (valid) {
                        if (!n) _invalid_parameter_noinfo();
                        if (h == *(void**)((char*)n + 4)) _invalid_parameter_noinfo();
                        p = *(Source**)((char*)h+8);
                    }
                }
            } while (valid == 1);
        }
        Unlock();
    }
    return result;
}
