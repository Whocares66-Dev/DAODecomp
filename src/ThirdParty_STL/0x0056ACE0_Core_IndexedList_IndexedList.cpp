namespace std {
struct wstring { int pad[7]; wstring(); ~wstring(); };
template<class A, class B> struct pair { A first; B second; };
template<class T> struct list {
    int unk0; void* head; int size;
    void* _Buyheadnode();
    list() { head = _Buyheadnode(); size = 0; }
    ~list();
};
template<class T> struct vector {
    void* first; void* last; void* end;
    vector() { first = 0; last = 0; end = 0; }
    ~vector();
};
}
namespace Core {
template<class T> class IndexedList {
public:
    int unk0;
    std::list<T> _List;
    int unk10;
    std::vector<T> _Vec;
    void CopyFrom(const IndexedList& source);
    IndexedList(const IndexedList& source);
};
}
typedef std::pair<unsigned int, std::wstring> Element;
// FUNCTION: 0x0056ACE0 Core::IndexedList<std::pair<unsigned int,std::wstring>>::IndexedList
Core::IndexedList<Element>::IndexedList(const Core::IndexedList<Element>& source)
    : _List(), _Vec()
{
    CopyFrom(source);
}
