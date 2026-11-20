#include <stddef.h>
void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring { ~wstring(); };
template<class K, class V> struct map {
    struct node { char pad[16]; V value; };
    struct iterator { map* owner; node* ptr; };
    int unk0; node* head;
    iterator* find(iterator*, const K*);
    iterator* erase(iterator*, iterator);
    void FUN_0062BC20(const K* key);
};
}
struct Item { int unk0; std::wstring text; };
// Finds a map entry, deletes its value and erases the entry.
// FUNCTION: 0x0062BC20
void std::map<int, void*>::FUN_0062BC20(const int* key) {
    iterator it;
    iterator* result = find(&it, key);
    iterator pos = *result;
    node* end = head;
    if (!pos.owner || pos.owner != this) _invalid_parameter_noinfo();
    if (pos.ptr != end) {
        if (!pos.owner) _invalid_parameter_noinfo();
        if (pos.ptr == pos.owner->head) _invalid_parameter_noinfo();
        Item* item = (Item*)pos.ptr->value;
        delete item;
        erase(&it, pos);
    }
}
