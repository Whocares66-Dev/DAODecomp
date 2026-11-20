namespace std {
template<class T> struct vector { void _Tidy() throw(); };
}
struct Map;
struct TreeIter { void* tree; void* node; TreeIter(void* t, void* n) : tree(t), node(n) {} };
namespace std {
template<class K, class V> struct map {
    int unk0;
    void* head;
    int size;
    TreeIter erase(TreeIter first, TreeIter last);
};
}
struct Map : std::map<unsigned long long, std::vector<unsigned int>> {
    int pad0[2];
    std::vector<void*> defaultValue;
    ~Map();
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
