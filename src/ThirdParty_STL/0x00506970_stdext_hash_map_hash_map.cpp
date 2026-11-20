#include <stddef.h>
namespace std {
template<class A, class B> struct pair { A first; B second; };
class wstring { int data[7]; public: ~wstring(); };
template<class T> class list {
    int unk0; void* head; int unk8; int unkC;
public:
    void clear();
    void _Tidy() throw() { clear(); operator delete(head); head = 0; }
};
template<class T> class vector {
    T* first; T* last; T* end;
public:
    void _Tidy() throw() { if (first) operator delete(first); first = 0; last = 0; end = 0; }
};
}
namespace stdext {
template<class K, class V> class hash_base {
public:
    int unk0;
    std::list<std::pair<K, V> > items;
    std::vector<void*> values;
    int unk20; int unk24; int unk28;
    __forceinline ~hash_base() { values._Tidy(); items._Tidy(); }
};
template<class K, class V> class hash_map {
public:
    hash_base<K, V> base;
    std::wstring text;
    ~hash_map();
};
}
// Destroys the string and associated containers.
// FUNCTION: 0x00506970
template<> stdext::hash_map<unsigned int, std::wstring>::~hash_map() {}
