#pragma once
#include <stdlib.h>
extern "C" _CRTIMP void __cdecl _invalid_parameter_noinfo(void);

namespace std {
struct wstring {
    wstring();
    wstring(const wstring&);
    ~wstring();
    int compare(unsigned, unsigned, const wchar_t*, unsigned) const;
    int pad0[5];
    unsigned len, cap;
};
}

namespace std {
template<class K>
struct _Tree {
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
        K key;
        void* second;
        char color;
        char isNil;
    };
    class const_iterator {
    public:
        const_iterator() : _Mycont(0), _Ptr(0) {}
        const_iterator(_Tree* c, _Node* p) : _Mycont(c), _Ptr(p) {}
        __declspec(noalias) void _Inc() throw();
        __forceinline _Node* operator->() const {
            _Tree* cont = _Mycont;
            _Node* ptr = _Ptr;
            if (cont == 0) _invalid_parameter_noinfo();
            if (ptr == cont->head) _invalid_parameter_noinfo();
            return ptr;
        }
        __forceinline bool operator==(const const_iterator& r) const {
            _Tree* cont = _Mycont;
            _Node* end = r._Ptr;
            if (cont == 0 || cont != r._Mycont) _invalid_parameter_noinfo();
            return _Ptr == end;
        }
        _Tree* _Mycont;
        _Node* _Ptr;
    };
    static _Node*& _Left(_Node* p) { return p->left; }
    _Node*& _Lmost() const { return _Left(head); }
    const_iterator begin() { return const_iterator(this, _Lmost()); }
    const_iterator end() { return const_iterator(this, head); }
    int unk0;
    _Node* head;
    unsigned int size;
    static void* _Buynode();
    _Tree() {
        head = (_Node*)_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~_Tree();
};
}

// Non-polymorphic, 0x2c bytes: tree at +0, default name at +0xc,
// and the shared void* fallback at +0x28. InputModes casts values to its group type.
class NamedWStringMap {
public:
    NamedWStringMap(void* defaultValue);
    ~NamedWStringMap();
    void* FUN_006003E0(void* key);
    struct Iterator {
        std::_Tree<std::wstring>::const_iterator it;
        bool valid;
    };
    void Begin(Iterator& i) {
        if (map.size != 0) {
            i.it = map.begin();
            i.valid = true;
        } else { i.valid = false; }
    }
    void* const& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    void Next(Iterator& i) {
        if (i.valid) {
            i.it._Inc();
            if (i.it == map.end()) i.valid = false;
        }
    }
    std::_Tree<std::wstring> map;  // +0x00
    std::wstring name;  // +0x0C
    void* defaultValue;  // +0x28
};

