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
template<class K, class V> class hash_map {
public:
    int unk0;
    std::list<std::pair<K, V> > items;
    std::vector<void*> values;
    __forceinline ~hash_map() { values._Tidy(); items._Tidy(); }

};
}
class StringMap {
    stdext::hash_map<unsigned int, std::wstring> items;
    int unk20; int unk24;
    std::wstring text;
public:
    ~StringMap();
};
// Destroys the string and associated containers.
// FUNCTION: 0x00519760
StringMap::~StringMap() {}







