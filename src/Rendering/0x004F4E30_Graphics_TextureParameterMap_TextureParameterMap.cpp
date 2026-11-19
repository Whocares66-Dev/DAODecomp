namespace Multithreading {
struct SynchSafePointer {
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

void __cdecl operator_delete(void* p);

struct Map;

struct TreeIter {
    Map* tree;
    void* node;
    TreeIter(Map* t, void* n) : tree(t), node(n) {}
};

struct TreeBase {
    int unk0;
    void* head;
    int size;
    int pad0[1];
    TreeIter erase(TreeIter first, TreeIter last);
    ~TreeBase() {
        erase(TreeIter((Map*)this, *(void**)head), TreeIter((Map*)this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};

struct Map : TreeBase {
    Multithreading::SynchSafePointer sync;
    ~Map();
};

// FUNCTION: 0x004F4E30
Map::~Map()
{
}
