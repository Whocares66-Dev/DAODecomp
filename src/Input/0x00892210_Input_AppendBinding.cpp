class InputBinding {
public:
    InputBinding(int key);
    int pad[3];
};

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
    int unk0;
    int first;
    int last;
    int unk3;
};
}

namespace stdext {
template<class K, class V>
struct hash_map {
    V* operator[](const K* key);
    int pad[4];
};
}

class Input {
public:
    class BindingList {
    public:
        void push_back(void* value);
        int pad[4];
    };
    int AppendBinding(int* key, int input);
    int BindingCount() { return bindings.first == 0 ? 0 : (bindings.last - bindings.first) / 12; }
    std::vector<InputBinding> bindings;
    stdext::hash_map<int, BindingList> bindingLists;
};

// FUNCTION: 0x00892210
int Input::AppendBinding(int* key, int input)
{
    bindings.push_back(InputBinding(*key));
    int count = BindingCount();
    key = (int*)(count + -1);
    bindingLists[(const int*)input]->push_back(&key);
    return BindingCount() + -1;
}
