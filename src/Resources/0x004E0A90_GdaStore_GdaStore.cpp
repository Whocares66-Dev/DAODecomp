namespace std {
struct _Tree {
    void* _Buynode();
};

template<class K, class V>
struct map {
    int unk0;
    void* head;
    unsigned int size;
    int pad0C;
    int unk10;
    map();
    ~map();
};
}

struct TreeNode {
    void* left;
    void* parent;
    void* right;
    char pad[9];
    unsigned char isNil;
};

class C2DASource;

template<class K, class V>
inline std::map<K, V>::map()
{
    head = ((std::_Tree*)this)->_Buynode();
    ((TreeNode*)head)->isNil = 1;
    ((TreeNode*)head)->parent = head;
    ((TreeNode*)head)->left = head;
    ((TreeNode*)head)->right = head;
    size = 0;
    unk10 = 0;
}

class GdaStore {
public:
    std::map<unsigned int, void*> environmentTables;   // +0x00
    std::map<int, void*> nameMap;                      // +0x14
    C2DASource** tableSlots;                           // +0x28
    int tableSlotCount;                                // +0x2C

    GdaStore();
};

// FUNCTION: 0x004E0A90
GdaStore::GdaStore()
{
    tableSlotCount = 0;
    tableSlots = 0;
}
