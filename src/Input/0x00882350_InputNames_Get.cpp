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
    InputNames();
    ~InputNames();
    static InputNames* Get();
};

// FUNCTION: 0x00882350
InputNames* InputNames::Get() {
    static InputNames s_instance;
    return &s_instance;
}
