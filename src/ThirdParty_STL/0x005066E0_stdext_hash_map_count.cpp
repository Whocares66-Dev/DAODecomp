// Candidate for 0x005066E0 stdext::hash_map<std::wstring,?>::count. Check: python tools/daocheck.py <this file>
// The game's stdext::hash_map is not the VC8 <hash_map> header (its count is a find()-and-compare with
// the iterator debug check), so this is a stand-in with the layout the packet gives.

#include <string>

void __cdecl _invalid_parameter_noinfo();

namespace stdext {
class hash_map {
public:
    int pad0;
    struct Node {
        Node* next;
        Node* prev;
    };
    struct List;
    struct iterator {
        const List* _Mycont;
        Node* _Ptr;
        iterator() : _Mycont(0), _Ptr(0) {}
        iterator(Node* n, const List* o) : _Mycont(o), _Ptr(n) {}
        bool operator==(const iterator& right) const {
            if (_Mycont == 0 || _Mycont != right._Mycont) {
                _invalid_parameter_noinfo();
            }
            return _Ptr == right._Ptr;
        }
        bool operator!=(const iterator& right) const {
            return !(*this == right);
        }
    };
    struct List {
        int unk0;
        Node* _Myhead;
        unsigned _Mysize;
        bool empty() const { return _Mysize == 0; }
        iterator end() { return iterator(_Myhead, this); }
    };
    List _List;
    iterator find(const std::wstring& key);
    unsigned int count(const std::wstring& key);
};
}

// FUNCTION: 0x005066E0 stdext::hash_map::count
unsigned int stdext::hash_map::count(const std::wstring& key) {
    if (!_List.empty()) {
        iterator e = _List.end();
        iterator it = find(key);
        if (it != e) {
            return 1;
        }
    }
    return 0;
}
