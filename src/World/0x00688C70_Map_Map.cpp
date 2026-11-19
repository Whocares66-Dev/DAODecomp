namespace std {
template<class T> struct vector {
    void _Tidy() throw();
};
}

struct Map;

struct TreeIter {
    Map* tree;
    void* node;
    TreeIter(Map* t, void* n) : tree(t), node(n) {}
};

struct Map {
    int unk0;
    void* head;
    int size;
    int pad0[2];
    std::vector<void*> defaultValue;
    ~Map();
    TreeIter erase(TreeIter first, TreeIter last);
    void _Tidy();
};

void __cdecl operator_delete(void* p);

// FUNCTION: 0x00688C70
Map::~Map()
{
    defaultValue._Tidy();
    erase(TreeIter(this, *(void**)head), TreeIter(this, head));
    operator_delete(head);
    head = 0;
    size = 0;
}
