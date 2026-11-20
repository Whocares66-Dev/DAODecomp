// Candidate for 0x00519DC0 stdext::_Hash<...>::clear.
// VC8 <xhash> clear(): _List.clear(); _Vec.assign(min_buckets + 1, end()); _Mask = 1; _Maxidx = 1;
// The end() iterator is the list cursor {list, head}, as in 0x00506A60 (ActorMember168Core ctor).

namespace std {
template<class T> struct list {
    void* unk0;
    void* head;
    int size;
    void clear();
};

template<class T> struct vector {
    int pad[4];
    void _Assign_n(int n, void* cursor);
};
}

namespace stdext {
struct Elem12;

struct ListCursor {
    void* list;
    void* node;
};

__forceinline ListCursor MakeCursor(std::list<Elem12>* l) {
    ListCursor r;
    r.node = l->head;
    r.list = l;
    return r;
}

struct _Hash {
    int pad0;
    std::list<Elem12> _List;
    std::vector<int> _Vec;
    int _Mask;
    int _Maxidx;
    void clear();
};
}

// FUNCTION: 0x00519DC0 stdext::_Hash::clear
void stdext::_Hash::clear() {
    _List.clear();
    ListCursor c = MakeCursor(&_List);
    _Vec._Assign_n(9, &c);
    _Mask = 1;
    _Maxidx = 1;
}
