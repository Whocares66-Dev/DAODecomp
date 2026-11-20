namespace std {
template<class T> struct vector { void _Tidy() throw(); };
struct TreeIter { void* tree; void* node; TreeIter(void* t, void* n) : tree(t), node(n) {} };
template<class K, class V> struct map {
    int unk0; void* head; int size; int pad0[5]; vector<void*> defaultValue;
    TreeIter erase(TreeIter first, TreeIter last);
    ~map();
};
}
namespace TexManager { enum TextureShape { }; struct PoolEntry { int value; }; }
void __cdecl operator_delete(void* p);
template<class K, class V> std::map<K,V>::~map() {
    defaultValue._Tidy();
    erase(TreeIter(this, *(void**)head), TreeIter(this, head));
    operator_delete(head);
    head = 0; size = 0;
}
// FUNCTION: 0x00849650 std::map<TexManager::TextureShape,std::vector<TexManager::PoolEntry>>::~map
template std::map<TexManager::TextureShape,std::vector<TexManager::PoolEntry>>::~map();

