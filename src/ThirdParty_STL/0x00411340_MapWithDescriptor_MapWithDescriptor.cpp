void __cdecl operator_delete(void* p);
namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class A, class B> struct pair;
template<class T> struct list;
template<class T> struct list_iter {
    list<T>* owner;
    void* node;
    list_iter(list<T>* o, void* n) : owner(o), node(n) {}
};
template<class T> struct list {
    int unk0;
    void* head;
    int size;
    int pad[3];
    list_iter<T> _Erase(list_iter<T> first, list_iter<T> last);
    ~list() {
        _Erase(list_iter<T>(this, *(void**)head), list_iter<T>(this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};
}
class MapWithDescriptor : public std::list<std::pair<std::wstring, int> > {
public:
    std::wstring name;
    ~MapWithDescriptor();
};
// FUNCTION: 0x00411340
MapWithDescriptor::~MapWithDescriptor() {}
