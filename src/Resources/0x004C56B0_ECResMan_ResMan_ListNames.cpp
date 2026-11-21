#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace Multithreading {

}

namespace std {
struct TreeIter {
    void* a;
    void* b;
};
template<class K, class V> struct pair {
    K first;
    V second;
    pair();
};
class wstring {
public:
    int find(const wstring& s, unsigned pos);
    int pad0[5];
    int unk14;
    int unk18;
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
};
class ECList {
public:
    int pad[4];
    void* GetNext_0xC(void* it);
};
}

class Stub {
public:
    void* ListFrontOrDefault(void* out);
};

class Resource {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual bool Visit(void* a, void* b, void* c, bool d);
    std::wstring name;
    int pad[(0x68 - 0x20) / 4];
    unsigned char flag68;
};

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    bool ListNames(void* a0, std::wstring* name, void* a2, void* a3, std::wstring* filter);
private:
    int pad0;
    ECBase::ECList list;
    int pad1[(0x5c - 0x14) / 4];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C56B0
bool ECResMan::ResMan::ListNames(void* a0, std::wstring* name, void* a2, void* a3, std::wstring* filter) {
    bool bVar8 = name->unk14 != 0;
    bool cVar4 = true;
    bool iVar1 = filter->unk14 != 0;
    std::pair<std::TreeIter, bool> p;
    if (Lock(0) == cVar4) {
        Resource* node = *(Resource**)((Stub*)&list)->ListFrontOrDefault(&p);
        while (p.second && cVar4 == true) {
            if (node->flag68 == 0) {
                if (!bVar8 || ((ECBase::ECString*)&node->name)->operator==(name)) {
                    if (!iVar1 || node->name.find(*filter, 0) < 0) {
                        cVar4 = node->Visit(a0, a2, a3, bVar8);
                    }
                    if (bVar8 == true) break;
                }
            }
            node = *(Resource**)list.GetNext_0xC(&p);
        }
        Unlock();
    }
    return cVar4;
}
