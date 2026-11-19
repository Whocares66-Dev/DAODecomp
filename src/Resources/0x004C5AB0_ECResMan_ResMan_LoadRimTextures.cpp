namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
    int pad[8];
};
}

namespace std {
template<class T> struct _Tree_iterator { int pad[2]; };
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}

namespace ECBase {
template<class T> class ECList {
public:
    void* ListFrontOrDefault(void* out);
    void* GetNext_0xC(void* it);
    int pad[0x12];
};
}

namespace ECResMan {
class RIMSource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int ReturnTwo();
    void LoadTextures();
    int pad0[0x19];
    bool closed;
};

class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    void LoadRimTextures();
private:
    int pad0;
    ECBase::ECList<int> list;
    int pad1[(0x5c - 4 - sizeof(ECBase::ECList<int>)) / 4];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C5AB0
void ECResMan::ResMan::LoadRimTextures() {
    if (Lock(0) == true) {
        {
            std::pair<std::_Tree_iterator<int>, bool> it;
            RIMSource* s = *(RIMSource**)list.ListFrontOrDefault(&it);
            while (it.second) {
                if (!s->closed && s->ReturnTwo() == 2) {
                    s->LoadTextures();
                }
                s = *(RIMSource**)list.GetNext_0xC(&it);
            }
        }
        Unlock();
        return;
    }
}
