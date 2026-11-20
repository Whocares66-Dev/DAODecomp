namespace std {
template<class T> struct list {
    void* unk0;
    T* head;
    unsigned size;
    __forceinline void clear() {
        T* p = head->next;
        head->next = head;
        head->prev = head;
        size = 0;
        while (p != head) {
            T* next = p->next;
            delete p;
            p = next;
        }
    }
};
template<class T> struct vector {
    int pad[4];
    void _Assign_n(int n, void* cursor);
};
}

namespace stdext {
struct Elem { Elem* next; Elem* prev; };
struct ListCursor { void* list; Elem* node; };
__forceinline ListCursor MakeCursor(std::list<Elem>* l) {
    ListCursor r;
    r.node = l->head;
    r.list = l;
    return r;
}
class hash_map {
public:
    int pad0;
    std::list<Elem> _List;
    std::vector<int> _Vec;
    int _Mask;
    int _Maxidx;
    void clear();
};
}

// FUNCTION: 0x0082BD10 stdext::hash_map<?,?>::clear
void stdext::hash_map::clear() {
    _List.clear();
    ListCursor c = MakeCursor(&_List);
    _Vec._Assign_n(9, &c);
    _Mask = 1;
    _Maxidx = 1;
}
