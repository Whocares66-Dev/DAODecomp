namespace std {
struct wstring {
    ~wstring();
};
template <class K, class V>
struct map {
    void* head;
    int size;
    void* find(void* out, void* key);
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
    bool HasName(void* name);
};

void __cdecl _invalid_parameter_noinfo();

struct FindOut {
    int first;
    int second;
};

// FUNCTION: 0x00881AA0
bool InputNames::HasName(void* name) {
    int ebx = names.size;
    FindOut local;
    int* p = (int*)names.find(&local, name);
    if (p[0] == 0 || p[0] != (int)&names) {
        _invalid_parameter_noinfo();
    }
    return p[1] != ebx;
}
