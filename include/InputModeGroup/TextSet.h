#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    void* wstring_copy(void* source);
    int pad[7];
};
template<class T> class _Tree {
public:
    struct Node {
        Node* left; Node* parent; Node* right;
        int pad[8]; unsigned char pad2; bool isNil;
    };
    _Tree() {
        head = (Node*)_Buynode();
        head->isNil = true;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~_Tree() { _Freeheadnode(head); }
    static void* _Buynode();
    static void _Freeheadnode(Node* p);
    int unk0; Node* head; unsigned int size;
};
template<class K, class V> class map : public _Tree<K> {
public:
    map() {}
    map(const map& other);
    void* map_copy(void* other);
};
}
namespace InputModeGroup {
class TextSet {
public:
    void* FUN_0088F280(int* out, std::wstring* key);
    bool Insert(const std::wstring& text, unsigned char* flag);
    TextSet(const TextSet& other);
    ~TextSet();
    TextSet(bool flag);
    std::map<std::wstring,bool> map0;
    std::wstring text;
    unsigned char flag;
};
}

