#include "Multithreading/Mutex.h"
#include <windows.h>
#include <xstring>
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include <string>
#include <sstream>
#include <memory>
#include <vector>
#include <hash_map>
#include <list>
// Keep the headers' independent legacy string implementations distinct.
namespace std {
template<class C, class T = char_traits<C>, class A = allocator<C> > class ec_basic_string;
typedef ec_basic_string<wchar_t> ec_wstring;
template<class C, class T, class A> class ec_string_iterator {
public:
    ec_string_iterator(C*, const void*);
};
template<class C, class T, class A> class ec_string_const_iterator {
public:
    ec_string_const_iterator(const C*, const void*);
};
}
#define basic_string ec_basic_string
#define wstring ec_wstring
#define _String_iterator ec_string_iterator
#define _String_const_iterator ec_string_const_iterator
#include "ECBase/ECString.h"
#undef _String_const_iterator
#undef _String_iterator
#undef wstring
#undef basic_string
#define ECString ResourceSourceString
#include "ECResMan/ResourceSource.h"
#undef ECString

struct Iter {
    void* node;
    void* head;
};
namespace std {
template<> pair<Iter, bool>::pair();
}

namespace stdext {
template<> class hash_map<std::wstring, int> : public hash_map<std::wstring, long> {
public:
    void find_pair(void* out, const std::ec_wstring& key);
};
}
typedef stdext::hash_map<std::wstring, int> TypeMap;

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
    { std::wstring lower;
    ((String*)name)->ToLowerAscii(&lower);
    if (Lock(0) == true) {
        typeMap.find_pair(&locals.f, ((ECBase::ECString*)&lower)->Right(3));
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
