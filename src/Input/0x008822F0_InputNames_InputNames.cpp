// Candidate for 0x008822F0 InputNames::~InputNames. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    ~wstring();
};
template <class K, class V>
struct map {
    ~map();
};
template <class T>
struct _Tree {
    ~_Tree();
};
}

struct Elem;

class InputNames : public std::_Tree<Elem> {
public:
    int pad0[11];
    std::map<std::wstring, void*> names;
public:
    ~InputNames();
};

// FUNCTION: 0x008822F0
InputNames::~InputNames() {
}
