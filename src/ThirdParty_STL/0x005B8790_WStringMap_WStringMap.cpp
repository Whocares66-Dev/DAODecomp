namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class K, class V> struct map;
}
void __cdecl operator_delete(void*);
struct TreeBase;
struct TreeIter {
    TreeBase* tree;
    void* node;
    TreeIter(TreeBase* t, void* n) : tree(t), node(n) {}
};
namespace std {
template<class K, class V> struct map {
    TreeIter erase(TreeIter first, TreeIter last);
};
}
struct TreeBase {
    int unk0;
    void* head;
    int size;
    ~TreeBase() {
        ((std::map<std::wstring, void*>*)this)->erase(TreeIter(this, *(void**)head), TreeIter(this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};
template<class T> class WStringMap : public TreeBase {
public:
    std::wstring name;
    T defaultValue;
    ~WStringMap();
};
// FUNCTION: 0x005B8790
template<class T> WStringMap<T>::~WStringMap() {}
template WStringMap<void*>::~WStringMap();
