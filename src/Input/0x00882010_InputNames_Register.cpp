namespace std {
struct wstring {
    int pad[7];
    ~wstring();
    void operator=(void* s);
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
    void Register(unsigned int* word, void* name);
};

void __cdecl _invalid_parameter_noinfo();

struct FindOut {
    int first;
    int second;
};

// FUNCTION: 0x00882010
void InputNames::Register(unsigned int* word, void* name) {
    if (this == 0) {
        _invalid_parameter_noinfo();
    }
    std::map<unsigned int, std::wstring>* words = (std::map<unsigned int, std::wstring>*)this;
    FindOut local;
    int* p = (int*)words->find(&local, word);
    if (p[0] == 0 || p[0] != (int)this) {
        _invalid_parameter_noinfo();
    }
    ((std::wstring*)words->operator[](word))->operator=(name);
    unsigned int* slot = (unsigned int*)names.operator[](name);
    *slot = *word;
}
