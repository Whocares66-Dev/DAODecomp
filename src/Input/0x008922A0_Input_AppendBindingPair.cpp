class InputBinding {
public:
    InputBinding(int key1, int key2);
    int pad0[3];
};

namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
    int size() const { return first == 0 ? 0 : (last - first) / 12; }
    int unk0;
    int first;
    int last;
    int unk1;
};
}

namespace stdext {
template<class K, class V>
struct hash_map {
    V* operator[](const K* key);
    int unk0[3];
};
}

class BindingList {
public:
    void push_back(void* value);
    int unk0;
};

class Input {
public:
    std::vector<InputBinding> bindings;
    stdext::hash_map<int, BindingList> map;
    int AppendBindingPair(int* key1, int* key2, int input);
};

// FUNCTION: 0x008922A0
int Input::AppendBindingPair(int* key1, int* key2, int input)
{
    bindings.push_back(InputBinding(*key1, *key2));
    key2 = (int*)(bindings.size() - 1);
    map[(const int*)input]->push_back(&key2);
    return bindings.size() - 1;
}
