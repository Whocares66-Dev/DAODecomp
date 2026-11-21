#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char pad[28];
};
struct Iter {
    void* node;
    void* head;
};
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    void find_pair(void* out, const K& key);
    int pad[10];
};
}

namespace Multithreading {

}

class String {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

namespace ECResMan {
class ResourceSource {
public:
 virtual ~ResourceSource();
 virtual bool RequestRead(void*, unsigned, unsigned, bool) = 0;
 virtual void* Find(void* name);
 char pad[0x64];
 bool closed;
};
}
namespace ECBase {
class ECString {
public:
    std::wstring Right(int n);
};

class ECList;

struct Head {
    char pad[0x24];
    ECList* list;
};

class ECList {
public:
    std::pair<std::Iter, bool>* ListFrontOrDefault(std::pair<std::Iter, bool>* out);
    std::pair<std::Iter, bool>* GetNext_0xC(std::pair<std::Iter, bool>* it);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    bool HasResource(void* name);
private:
    int pad0[5];
    stdext::hash_map<std::wstring, int> typeMap;
    int pad1[(0x5c - 0x14 - 0x28) / 4];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C5E40
bool ECResMan::ResMan::HasResource(void* name) {
    bool found = false;
    struct Locals { std::pair<std::Iter, bool> it; struct FindResult { std::Iter first; bool second; } f; } locals;


    { std::wstring lower;
    ((String*)name)->ToLowerAscii(&lower);
    if (Lock(0) == true) {
        typeMap.find_pair(&locals.f, ((ECBase::ECString*)&lower)->Right(3));
        if (locals.f.second) {
            void* entry = ((volatile std::Iter*)&locals.f.first)->node;

            if (entry == 0) {
                _invalid_parameter_noinfo();
            }
            void* head = locals.f.first.head;
            if (head == (void*)((void**)entry)[1]) {
                _invalid_parameter_noinfo();
            }
            ECBase::ECList* list = ((ECBase::Head*)head)->list;
            std::pair<std::Iter, bool>* p = list->ListFrontOrDefault(&locals.it);
            ECResMan::ResourceSource* node = (ECResMan::ResourceSource*)p->first.node;
            while (locals.it.second && !found) {
                if (!node->closed) {
                    found = node->Find(&lower) != 0;
                }
                p = list->GetNext_0xC(&locals.it);
                node = (ECResMan::ResourceSource*)p->first.node;
            }
        }
        Unlock();
    }
    }
    return *(volatile bool*)&found;
}










