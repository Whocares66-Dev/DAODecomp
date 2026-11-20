// Constructs a _Tree (map header): buys the head node, then stores the 16-byte traits argument.

struct Stub {
    unsigned int unk0;
    void Reset_Id_0x00_Floats_0x08_0x0C();
};
void Stub::Reset_Id_0x00_Floats_0x08_0x0C() { unk0 = 0; }

struct LodMapTraits {
    unsigned int unk0, unk4, unk8, unkC;
};

namespace std {
template<class T> class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        char pad[0x21 - 0x0c];
        bool isNil;
    };
    _Tree(T t);
    void* _Buynode();
    int unk0;
    Node* head;
    unsigned int size;
    int unkC;
    T _Tr;
};

template<class T> _Tree<T>::_Tree(T t) {
    head = (Node*)_Buynode();
    head->isNil = true;
    head->parent = head;
    head->left = head;
    head->right = head;
    size = 0;
    ((Stub*)&_Tr)->Reset_Id_0x00_Floats_0x08_0x0C();
    _Tr = t;
}
}

// FUNCTION: 0x00618740 std::_Tree<LodMapTraits>::_Tree
template std::_Tree<LodMapTraits>::_Tree(LodMapTraits);
