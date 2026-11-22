namespace std { struct wstring { int pad[7]; }; }
class InputModeGroup {
public:
 bool AllowsInput(const std::wstring& text);
 bool BarsInput(const std::wstring& text);
};
extern "C" void __cdecl _invalid_parameter_noinfo();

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
class InputModes {
public:
 int pad0[44]; InputModeGroup* slots[3]; NamedWStringMap map;
 bool AllowsInput(const std::wstring& text);
};
// FUNCTION: 0x0088EDE0
bool InputModes::AllowsInput(const std::wstring& text) {
 volatile bool found = false;
 unsigned i=0;
 InputModeGroup** slot = slots;
 for (; i<3; ++i, ++slot) {
  if ((*slot)) {
   if (!(const bool&)found) {
    bool result = (*slot)->AllowsInput(text);
    found = false;
    if (result) found = true;
   } else found = true;
   if ((*slot)->BarsInput(text)) return false;
  }
 }

 NamedWStringMap::Iterator iter;
 for (map.Begin(iter); iter.valid; map.Next(iter)) {
  if (!(const bool&)found) {
   bool result = map.Value(iter)->AllowsInput(text);
   found = false;
   if (result) found = true;
  } else found = true;
  if (map.Value(iter)->BarsInput(text)) return false;
 }
 return found;
}
