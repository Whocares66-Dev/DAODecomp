#pragma once
#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { public: wstring(); ~wstring(); int compare(unsigned, unsigned, const wchar_t*, unsigned) const; int pad0[5]; unsigned len, cap; };
template<class K, class V> class map { public:
 void* _Lbound(const void* key); void* find(void* out, void* key); unsigned erase(void* key); bool insert(const void* name, const V& group); V* operator[](K* key);
 int unk0; void* head;
};
template<class K, class V> class pair { public: pair(const void*, const V&); ~pair(); int pad0[0xa4 / 4]; };
}
class InputModeGroup { public:
 InputModeGroup(); InputModeGroup(const InputModeGroup&); InputModeGroup& operator=(const InputModeGroup&); ~InputModeGroup();
 bool AllowsInput(const std::wstring&); bool BarsInput(const std::wstring&); bool AllowsText(const std::wstring&); bool BarsText(const std::wstring&);
 int pad0[0x22];
};
namespace std {

template<class T> class _Tree {
public:
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
        std::wstring key;
        T second;
    };
    class const_iterator {
    public:
        const_iterator() : _Mycont(0), _Ptr(0) {}
        const_iterator(_Tree* c, _Node* p) : _Mycont(c), _Ptr(p) {}
        __declspec(noalias) void _Inc();
        __forceinline _Node* operator->() const {
            _Tree* cont = _Mycont;
            _Node* ptr = _Ptr;
            if (cont == 0) _invalid_parameter_noinfo();
            if (ptr == cont->_Myhead) _invalid_parameter_noinfo();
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
    const_iterator begin() { return const_iterator(this, _Myhead->left); }
    const_iterator end() { return const_iterator(this, _Myhead); }
    unsigned size() const { return _Mysize; }
    int pad0;
    _Node* _Myhead;
    unsigned _Mysize;
};
}
class NamedWStringMap {
public:
    NamedWStringMap(void*);
    struct Iterator {
        std::_Tree<InputModeGroup*>::const_iterator it;
        bool valid;
    };
    void Begin(Iterator& i) {
        if (map.size() != 0) {
            i.it = map.begin();
            i.valid = true;
        } else { i.valid = false; }
    }
    InputModeGroup* const& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    void Next(Iterator& i) {
        if (i.valid) {
            i.it._Inc();
            if (i.it == map.end()) i.valid = false;
        }
    }
    std::_Tree<InputModeGroup*> map;
    std::wstring defaultName;
    InputModeGroup* defaultValue;
};

class InputModes { public:
 class GroupByName { public: GroupByName(InputModeGroup); ~GroupByName(); std::map<std::wstring, InputModeGroup> map; int pad8[(0xb0-8)/4]; };
 InputModes(); static void* Get();
 int* FindName(int*, void*); bool AllowsInput(const std::wstring&); bool AllowsText(const std::wstring&); void Pop(void*); void* GroupAt(void*); void DefineGroup(void*); void Group(void*); void Activate(int*, std::wstring*); void Push(std::wstring*); void Deactivate(int*, void*);
 int* FUN_00890300(int*, InputModes*, int*, const std::pair<const std::wstring, InputModeGroup>&);
 GroupByName groupByName; InputModeGroup* slots[3]; NamedWStringMap map;
};
