// Candidate for 0x0088F9A0 InputModeGroup::TextSet::TextSet.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};

template <class T>
class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        int pad[8];
        unsigned char pad2;
        bool isNil;
    };
    _Tree() {
        head = (Node*)_Buyheadnode();
        head->isNil = true;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~_Tree() { _Freeheadnode(head); }
    static void* _Buyheadnode();
    static void _Freeheadnode(Node* p);
    int unk0;
    Node* head;
    unsigned int size;
};
}

namespace InputModeGroup {
class TextSet : public std::_Tree<std::wstring> {
public:
    TextSet(bool flag);
    std::wstring name;
    bool flag;
};
}

// FUNCTION: 0x0088F9A0
InputModeGroup::TextSet::TextSet(bool flag)
{
    this->flag = flag;
}
