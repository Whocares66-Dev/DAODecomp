#include <stdlib.h>
void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring;
template<class K, class V> struct map {
    struct node { char pad[0x28]; V value; };
    struct iterator { void* owner; node* ptr; };
    struct result { iterator it; char found; };
    result* find(result*, const K*);
    iterator* erase(iterator*, iterator);
    bool FUN_005B82A0(const K*, bool);
};
}
struct Resource { virtual void Destroy(unsigned); char pad[0x1c]; int refs; };
// Finds an entry, decrements its reference count or erases and destroys it.
// FUNCTION: 0x005B82A0
bool std::map<std::wstring, Resource*>::FUN_005B82A0(const std::wstring* key, bool force) {
    result r;
    find(&r, key);
    if (r.found) {
    iterator it; it.owner = r.it.owner;
    if (!it.owner) _invalid_parameter_noinfo();
    it.ptr = r.it.ptr;
    if (it.ptr == *(node**)((char*)it.owner + 4)) _invalid_parameter_noinfo();
    Resource* p = it.ptr->value;
    if (p->refs == 1 || force) {
    erase(&r.it, it);
    p->Destroy(1);
    } else { --p->refs; }
    return true;
    }
    return false;
}



