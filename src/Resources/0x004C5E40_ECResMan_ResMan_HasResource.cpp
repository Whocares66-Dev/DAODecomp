#include "Multithreading/Mutex.h"
#include "ECBase/ECString.h"
#include <hash_map>
#include <utility>

struct Iter {
    void* node;
    void* head;
};
template<> std::pair<Iter, bool>::pair();

namespace stdext {
template<> class hash_map<ECBase::ECString, int> : public hash_map<ECBase::ECString, long> {
public:
    void find_pair(void* out, const ECBase::ECString& key);
};
}
typedef stdext::hash_map<ECBase::ECString, int> TypeMap;

namespace ECBase {
class ECList;
struct Head {
    char pad[0x24];
    ECList* list;
};
class ECList {
public:
    std::pair<Iter, bool>* ListFrontOrDefault(std::pair<Iter, bool>* out);
    std::pair<Iter, bool>* GetNext_0xC(std::pair<Iter, bool>* it);
};
}

class String : public ECBase::ECString {
public:
    ECBase::ECString* ToLowerAscii(ECBase::ECString*);
};

namespace ECResMan {
class Resource;
class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(Resource*, unsigned, unsigned, bool) = 0;
    virtual void* Find(ECBase::ECString*);
    int pad04[(0x68 - 4) / 4];
    bool closed;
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
    TypeMap typeMap;
    int pad1[(0x5c - 0x14 - 0x28) / 4];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C5E40
bool ECResMan::ResMan::HasResource(void* name) {
    bool found = false;
    struct Locals { std::pair<Iter, bool> it; struct FindResult { Iter first; bool second; } f; } locals;
    { ECBase::ECString lower;
    ((String*)name)->ToLowerAscii(&lower);
    if (Lock(0) == true) {
        typeMap.find_pair(&locals.f, lower.Right(3));
        if (locals.f.second) {
            void* entry = ((volatile Iter*)&locals.f.first)->node;
            if (entry == 0) {
                _invalid_parameter_noinfo();
            }
            void* head = locals.f.first.head;
            if (head == (void*)((void**)entry)[1]) {
                _invalid_parameter_noinfo();
            }
            ECBase::ECList* list = ((ECBase::Head*)head)->list;
            std::pair<Iter, bool>* p = list->ListFrontOrDefault(&locals.it);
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
