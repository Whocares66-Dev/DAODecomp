#include <windows.h>

namespace std {
template<class T> struct vector {
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk[4];
};

template<class T> struct list {
    list(unsigned int a);
    list(const list& o);
    int unk[4];
};
}

struct BindingList { int unk0; };

struct Binding { int unk0; };

namespace stdext {
template<class K, class V> struct hash_map {
    hash_map(std::list<int> c);
};
}

class Input {
public:
    std::vector<Binding> bindings;
    stdext::hash_map<int, BindingList> map;
    Input();
};

// FUNCTION: 0x00891BC0
Input::Input()
    : bindings(0), map(std::list<int>(0))
{
}
