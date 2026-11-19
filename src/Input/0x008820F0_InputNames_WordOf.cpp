namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
template <class K, class V>
struct map {
    void* head;
    int size;
    void* find(void* out, void* key);
    void* operator[](void* key);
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
    unsigned int* WordOf(unsigned int* out, void* name);
};

void __cdecl _invalid_parameter_noinfo();

struct FindOut {
    int first;
    int second;
};

// FUNCTION: 0x008820F0
unsigned int* InputNames::WordOf(unsigned int* out, void* name) {
    int ebp = names.size;
    FindOut local;
    int* p = (int*)names.find(&local, name);
    if (p[0] == 0 || p[0] != (int)&names) {
        _invalid_parameter_noinfo();
    }
    if (p[1] == ebp) {
        *out = 0;
        return out;
    }
    unsigned int* v = (unsigned int*)names.operator[](name);
    *out = *v;
    return out;
}
