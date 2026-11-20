namespace ECMemory {
void operator_delete(void* p);
}

struct Elem36;

namespace std {
template <class T>
struct list {
    void* unk0;
    void* head;
    int size;
    void* _Buyheadnode();
    void clear();
    list() {
        head = _Buyheadnode();
        size = 0;
    }
    ~list();
};
}

namespace EC {
namespace Cutscene {
struct ListCursor {
    void* list;
    void* node;
};

__forceinline ListCursor MakeCursor(std::list<Elem36>* l) {
    ListCursor r;
    r.node = l->head;
    r.list = l;
    return r;
}

struct Member10 {
    int pad[4];
    void FUN_006AFE40(int n, ListCursor* p);
};

class hash_map {
public:
    int unk0;
    std::list<Elem36> unk4;
    Member10 unk10;
    int unk20;
    int unk24;
    hash_map(void* a, void* b);
    ~hash_map();
};
}
}

// FUNCTION: 0x004C7000
EC::Cutscene::hash_map::hash_map(void* a, void* b)
{
    ListCursor c = MakeCursor(&unk4);
    unk10.FUN_006AFE40(9, &c);
    unk20 = 1;
    unk24 = 1;
}
